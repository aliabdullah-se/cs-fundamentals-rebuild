// Lab 13, Task 1: Campus Navigator (BFS and Shortest Path)

#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
using namespace std;

// Same node as Lab 12, one walkway entry in a place's list
struct Node {
    int v;
    Node* next;
    Node(int val) : v(val), next(nullptr) {}
};

class CampusMap {
private:
    Node** head;
    int n;
    string* places;
    void insertSorted(int u, int v);
    void bfsFrom(int src, int dist[], int parent[]) const;
    bool validPlace(int index) const { return index >= 0 && index < n; }

public:
    CampusMap(int n, const string nm[]);
    ~CampusMap();
    CampusMap(const CampusMap &) = delete;
    CampusMap &operator=(const CampusMap &) = delete;
    void addPath(int u, int v);
    void bfs(int src) const;
    int minSteps(int src, int dst) const;
    void printPath(int src, int dst) const;
    void placesWithin(int src, int k) const;
};

// Time: O(V) to set up the empty lists and copy the names
CampusMap::CampusMap(int n, const string nm[]) {
    if (n < 0 || (n > 0 && nm == nullptr))
        throw invalid_argument("Provide names for a nonnegative place count");
    this->n = n;
    head = new Node*[n];
    places = new string[n];
    for (int i = 0; i < n; i++) {
        head[i] = nullptr;
        places[i] = nm[i];
    }
}

// Time: O(V + E) because every node of every list gets deleted once
CampusMap::~CampusMap() {
    for (int i = 0; i < n; i++) {
        Node* cur = head[i];
        while (cur != nullptr) {
            Node* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
    delete[] head;
    delete[] places;
}

// Keeps the list of u in ascending order, duplicates are ignored
// Time: O(deg(u)) since we may walk the whole list of u
void CampusMap::insertSorted(int u, int v) {
    Node* prev = nullptr;
    Node* cur = head[u];
    while (cur != nullptr && cur->v < v) {
        prev = cur;
        cur = cur->next;
    }
    if (cur != nullptr && cur->v == v) return;  // already there
    Node* fresh = new Node(v);
    fresh->next = cur;
    if (prev != nullptr) prev->next = fresh;
    else head[u] = fresh;
}

// A walkway works both ways so it goes into both lists
// Time: O(deg(u) + deg(v))
void CampusMap::addPath(int u, int v) {
    if (!validPlace(u) || !validPlace(v) || u == v)
        return;
    insertSorted(u, v);
    insertSorted(v, u);
}

// Plain BFS that prints the places in the order they get visited
// Time: O(V + E), Space: O(V) for the visited array and the queue
void CampusMap::bfs(int src) const {
    if (!validPlace(src)) {
        cout << "Invalid starting place.\n";
        return;
    }
    bool* visited = new bool[n]();
    queue<int> q;
    visited[src] = true;  // marked when pushed so nobody enters the queue twice
    q.push(src);
    bool first = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (!first) cout << ", ";
        cout << places[u];
        first = false;
        for (Node* p = head[u]; p != nullptr; p = p->next) {
            if (!visited[p->v]) {
                visited[p->v] = true;
                q.push(p->v);
            }
        }
    }
    cout << endl;
    delete[] visited;
}

// Same BFS but it records the distance and the parent of every place it reaches
// dist = -1 doubles as the "not visited yet" flag
// Time: O(V + E), Space: O(V) for the queue
void CampusMap::bfsFrom(int src, int dist[], int parent[]) const {
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }
    queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (Node* p = head[u]; p != nullptr; p = p->next) {
            int v = p->v;
            // When two routes have equal length, the first discovery fixes the
            // parent. Sorted adjacency lists make that choice reproducible.
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                // Mark the first predecessor so the same BFS can later reconstruct a shortest route.
                parent[v] = u;
                q.push(v);
            }
        }
    }
}

// Time: O(V + E) because it is just one BFS
int CampusMap::minSteps(int src, int dst) const {
    if (!validPlace(src) || !validPlace(dst))
        return -1;
    int* dist = new int[n];
    int* parent = new int[n];
    bfsFrom(src, dist, parent);
    int ans = dist[dst];
    delete[] dist;
    delete[] parent;
    return ans;
}

// Walks back from dst to src using parent, then prints it the right way round
// Time: O(V + E) for the BFS plus O(V) to rebuild the path
void CampusMap::printPath(int src, int dst) const {
    if (!validPlace(src) || !validPlace(dst)) {
        cout << "Invalid path endpoint.\n";
        return;
    }
    int* dist = new int[n];
    int* parent = new int[n];
    bfsFrom(src, dist, parent);

    if (dist[dst] == -1) {
        cout << "No path from " << places[src] << " to " << places[dst] << endl;
    } else {
        // Each parent step decreases BFS distance by one. A shortest path therefore visits at
        // most n distinct places.
        int* path = new int[n];
        int len = 0;
        for (int cur = dst; cur != -1; cur = parent[cur]) {
            path[len++] = cur;
        }
        for (int i = len - 1; i >= 0; i--) {
            cout << places[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << endl;
        delete[] path;
    }
    delete[] dist;
    delete[] parent;
}

// Prints every place that is at most k steps away, in index order
// Time: O(V + E) for the BFS plus O(V) for the scan
void CampusMap::placesWithin(int src, int k) const {
    if (!validPlace(src) || k < 0) {
        cout << "Invalid starting place or step limit.\n";
        return;
    }
    int* dist = new int[n];
    int* parent = new int[n];
    bfsFrom(src, dist, parent);

    cout << "Within " << k << " steps of " << places[src] << ":" << endl;
    bool first = true;
    for (int i = 0; i < n; i++) {
        // Positive distances exclude both unreachable places (-1) and the starting point (0).
        // A radius of zero lists nothing.
        if (dist[i] > 0 && dist[i] <= k) {
            if (!first) cout << " ";
            cout << places[i] << "(" << dist[i] << ")";
            first = false;
        }
    }
    cout << endl;
    delete[] dist;
    delete[] parent;
}


int main() {
    string nm[] = {"Main Gate", "Admin Block", "Parking", "CS Block", "Library",
                   "Cafeteria", "Mosque", "Sports Complex", "Hostel", "Observatory"};
    CampusMap c(10, nm);

    c.addPath(0, 1);
    c.addPath(0, 2);
    c.addPath(1, 3);
    c.addPath(1, 4);
    c.addPath(2, 5);
    c.addPath(4, 5);
    c.addPath(3, 6);
    c.addPath(5, 7);
    c.addPath(7, 8);
    c.addPath(6, 8);

    cout << "bfs(0):" << endl;
    c.bfs(0);

    cout << endl << "minSteps(0,8): " << c.minSteps(0, 8) << endl;

    cout << endl << "printPath(0,8):" << endl;
    c.printPath(0, 8);

    cout << endl << "minSteps(3,2): " << c.minSteps(3, 2) << endl;

    cout << endl << "printPath(3,2):" << endl;
    c.printPath(3, 2);

    cout << endl << "placesWithin(0,2):" << endl;
    c.placesWithin(0, 2);

    cout << endl << "minSteps(0,9): " << c.minSteps(0, 9) << endl;

    cout << endl << "printPath(0,9):" << endl;
    c.printPath(0, 9);

    cout << endl << "bfs(8):" << endl;
    c.bfs(8);

    return 0;
}

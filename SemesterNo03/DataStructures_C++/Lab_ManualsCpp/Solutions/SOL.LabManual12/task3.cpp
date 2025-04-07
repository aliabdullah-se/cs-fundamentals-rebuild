#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
using namespace std;

struct Node {
    int v;      // the neighbour
    Node* next;
    Node(int x, Node* n = nullptr) : v(x), next(n) {}
};

/*
  Think about it: yes, n - 1 cables can still have a cycle if the network is in
  more than one part. Network b has 6 computers and 4 cables. If we add the cable
  (4,5) it has 5 cables, which is n - 1, but PC1, PC2 and Server still form a loop
  (0 - 1 - 2 - 0) and PC3, PC4, PC5 are not connected to the server at all. So it
  has a cycle and is not connected. The "n - 1 edges means tree" rule only works
  if the graph is already connected (or already has no cycle).
*/

class LabNetwork {
private:
    Node** head;
    int n;
    long long cables;  // number of undirected cables
    string* names;

    // O(degree of u)
    void insertSorted(int u, Node* fresh) {
        Node** link = &head[u];
        // The cursor points to the slot that owns the next node. It starts at
        // the list head and can move to a next field without a separate head case.
        while (*link != nullptr && (*link)->v < fresh->v)
            link = &(*link)->next;
        fresh->next = *link;
        *link = fresh;
    }

    // O(V + E)
    // Each cable appears in both adjacency lists. Parent identifies the reverse of the current DFS edge.
    bool cycleDFS(int u, int parent, bool visited[]) const {
        visited[u] = true;
        for (Node* p = head[u]; p != nullptr; p = p->next) {
            int v = p->v;
            if (!visited[v]) {
                if (cycleDFS(v, u, visited))
                    return true;
            }
            else if (v != parent) {
                // already visited and not the one we came from, so a second route exists
                return true;
            }
        }
        return false;
    }

    // O(V + E)
    void markDFS(int u, bool visited[]) const {
        visited[u] = true;
        for (Node* p = head[u]; p != nullptr; p = p->next)
            if (!visited[p->v])
                markDFS(p->v, visited);
    }

public:
    // O(V)
    LabNetwork(int n, const string nm[]) {
        if (n < 0 || (n > 0 && nm == nullptr))
            throw invalid_argument("Provide names for a nonnegative computer count");
        this->n = n;
        cables = 0;
        head = new Node*[n];
        names = new string[n];
        for (int i = 0; i < n; i++) {
            head[i] = nullptr;
            names[i] = nm[i];
        }
    }

    LabNetwork(const LabNetwork &) = delete;
    LabNetwork &operator=(const LabNetwork &) = delete;

    // O(V + E)
    ~LabNetwork() {
        for (int i = 0; i < n; i++) {
            Node* p = head[i];
            while (p != nullptr) {
                Node* temp = p;
                p = p->next;
                delete temp;
            }
        }
        delete[] head;
        delete[] names;
    }

    // O(degree of u + degree of v)
    void addCable(int u, int v) {
        if (u < 0 || u >= n || v < 0 || v >= n || u == v)
            return;
        // The adjacency list is sorted. Once a neighbor exceeds v, the rest of the list cannot
        // contain the requested cable.
        for (const Node* node = head[u]; node != nullptr && node->v <= v; node = node->next) {
            if (node->v == v)
                return;
        }

        // Allocate both directions before changing either list.
        auto forward = make_unique<Node>(v);
        auto backward = make_unique<Node>(u);
        insertSorted(u, forward.release());
        insertSorted(v, backward.release());
        // Two adjacency entries represent one physical cable. Count it only after linking both
        // endpoints.
        ++cables;
    }

    // O(1)
    long long cableCount() const {
        return cables;
    }

    // O(V + E)
    bool hasCycle() const {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        bool found = false;
        // the network can be in several parts so every unvisited vertex gets a start
        for (int i = 0; i < n && !found; i++)
            if (!visited[i])
                found = cycleDFS(i, -1, visited);
        delete[] visited;
        return found;
    }

    // O(V + E)
    bool isConnected() const {
        if (n == 0)
            return false;
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        markDFS(0, visited);
        bool all = true;
        for (int i = 0; i < n; i++)
            if (!visited[i])
                all = false;
        delete[] visited;
        return all;
    }

    // O(V + E)
    bool isTree() const {
        return isConnected() && !hasCycle();
    }

    // O(V + E)
    void unreachable() const {
        if (n == 0) {
            cout << "The network is empty.\n";
            return;
        }
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        markDFS(0, visited);
        cout << "Not reachable from " << names[0] << ":";
        bool any = false;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                cout << " " << names[i];
                any = true;
            }
        }
        if (!any)
            cout << " none";
        cout << endl;
        delete[] visited;
    }
};

int main() {
    string nm[] = { "Server", "PC1", "PC2", "PC3", "PC4", "PC5" };
    cout << boolalpha;

    LabNetwork a(6, nm);
    a.addCable(0, 1);
    a.addCable(0, 2);
    a.addCable(2, 3);
    a.addCable(2, 4);
    a.addCable(4, 5);

    cout << "Network a" << endl;
    cout << "cableCount(): " << a.cableCount() << endl;
    cout << "hasCycle, isConnected, isTree: " << a.hasCycle() << " " << a.isConnected()
         << " " << a.isTree() << endl;
    a.unreachable();

    a.addCable(3, 5);
    cout << endl << "After adding cable (3,5)" << endl;
    cout << "cableCount(): " << a.cableCount() << endl;
    cout << "hasCycle, isConnected, isTree: " << a.hasCycle() << " " << a.isConnected()
         << " " << a.isTree() << endl;

    LabNetwork b(6, nm);
    b.addCable(0, 1);
    b.addCable(1, 2);
    b.addCable(0, 2);
    b.addCable(3, 4);

    cout << endl << "Network b" << endl;
    cout << "hasCycle, isConnected, isTree: " << b.hasCycle() << " " << b.isConnected()
         << " " << b.isTree() << endl;
    b.unreachable();

    b.addCable(4, 5);
    cout << endl << "Network b after adding cable (4,5)" << endl;
    cout << "cableCount(): " << b.cableCount() << " (that is n - 1 cables)" << endl;
    cout << "hasCycle, isConnected, isTree: " << b.hasCycle() << " " << b.isConnected()
         << " " << b.isTree() << endl;

    return 0;
}

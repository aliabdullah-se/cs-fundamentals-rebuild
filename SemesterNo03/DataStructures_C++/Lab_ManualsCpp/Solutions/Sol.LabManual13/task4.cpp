// Lab 13, Task 4: Two Teams (Bipartite Check with BFS)

#include <iostream>
#include <queue>
#include <string>
using namespace std;

// Same node as Lab 12, one rival in a player's list
struct Node {
    int v;
    Node* next;
    Node(int val) : v(val), next(nullptr) {}
};

class RivalryGraph {
private:
    Node** head;
    int n;
    string* names;
    void insertSorted(int u, int v);

public:
    RivalryGraph(int n, const string nm[]);
    ~RivalryGraph();
    void addRivalry(int u, int v);
    bool makeTeams() const;
};

// Time: O(V) to set up the lists and copy the names
RivalryGraph::RivalryGraph(int n, const string nm[]) {
    this->n = n;
    head = new Node*[n];
    names = new string[n];
    for (int i = 0; i < n; i++) {
        head[i] = nullptr;
        names[i] = nm[i];
    }
}

// Time: O(V + E), every node is deleted once
RivalryGraph::~RivalryGraph() {
    for (int i = 0; i < n; i++) {
        Node* cur = head[i];
        while (cur != nullptr) {
            Node* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
    delete[] head;
    delete[] names;
}

// Keeps the list of u in ascending order, duplicates are ignored
// Time: O(deg(u))
void RivalryGraph::insertSorted(int u, int v) {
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

// A rivalry goes both ways so it is added to both lists
// Time: O(deg(u) + deg(v))
void RivalryGraph::addRivalry(int u, int v) {
    insertSorted(u, v);
    insertSorted(v, u);
}

// BFS colouring. team: -1 = no team, 0 = Team A, 1 = Team B
// Time: O(V + E), every player is pushed once and every list is read once
// Space: O(V) for the team array and the queue
bool RivalryGraph::makeTeams() const {
    int* team = new int[n];
    for (int i = 0; i < n; i++) team[i] = -1;

    // The outer loop covers players that the first BFS could not reach
    for (int s = 0; s < n; s++) {
        // Each disconnected group can swap its two teams independently.
        // A fresh seed is needed even after the first group passes the check.
        if (team[s] != -1) continue;

        team[s] = 0;
        queue<int> q;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (Node* p = head[u]; p != nullptr; p = p->next) {
                int v = p->v;
                // Assign the team before enqueueing. If two rivals reach this player in the
                // same round, the second must check the existing choice.
                if (team[v] == -1) {
                    team[v] = 1 - team[u];  // opposite team of the one we came from
                    q.push(v);
                } else if (team[v] == team[u]) {
                    // A same-team edge contradicts alternation and exposes an odd cycle.
                    cout << "Not possible: " << names[u] << " and " << names[v]
                         << " would be in the same team" << endl;
                    delete[] team;
                    return false;
                }
            }
        }
    }

    cout << "Team A:";
    for (int i = 0; i < n; i++) {
        if (team[i] == 0) cout << " " << names[i];
    }
    cout << endl;

    cout << "Team B:";
    for (int i = 0; i < n; i++) {
        if (team[i] == 1) cout << " " << names[i];
    }
    cout << endl;

    delete[] team;
    return true;
}


int main() 
{
    string nm[] = {"Ali", "Bilal", "Chand", "Danish", "Ehsan", "Faraz", "Gul"};
    RivalryGraph g(7, nm);

    g.addRivalry(0, 1);
    g.addRivalry(0, 3);
    g.addRivalry(2, 1);
    g.addRivalry(2, 4);
    g.addRivalry(3, 5);

    cout << "makeTeams():" << endl;
    bool ok = g.makeTeams();
    cout << "returns " << (ok ? "true" : "false") << endl;

    // Now Ali and Chand are rivals too, which makes a triangle
    g.addRivalry(0, 2);

    cout << endl << "after addRivalry(0,2)" << endl;
    cout << "makeTeams():" << endl;
    ok = g.makeTeams();
    cout << "returns " << (ok ? "true" : "false") << endl;

    return 0;
}

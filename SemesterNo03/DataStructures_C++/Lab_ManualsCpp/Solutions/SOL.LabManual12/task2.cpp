#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

struct Node {
    int v;      // the neighbour
    Node* next;
    Node(int x, Node* n = nullptr) : v(x), next(n) {}
};

/*
  Trace of dfs(0), and why Usman is printed before Ayesha:

  dfs(0) prints Ahmed. Ahmed's list is Fatima, Hassan so it goes to Fatima first.
  dfs(1) prints Fatima. Her list is Ahmed (visited), Hassan, Ayesha, so Hassan comes
  before Ayesha because 2 < 3.
  dfs(2) prints Hassan. His list is Ahmed (visited), Fatima (visited), Usman, so it
  goes to Usman.
  dfs(4) prints Usman. His list is Hassan (visited), Ayesha, and Ayesha is not
  visited yet, so we go to her from Usman.
  dfs(3) prints Ayesha. Everything around her is visited so we start coming back.

  So Ayesha is reached through Usman, deep inside the recursion, before dfs(1) gets
  to look at her in its own list. DFS keeps going deeper first and only comes back
  when it is stuck, it does not finish all the neighbours of Fatima first.
*/

class FriendNetwork {
private:
    Node** head;    // head[u] = first node of the list of u
    int n;          // number of students
    string* names;

    // O(degree of u), has to walk the list to find the right spot
    void insertSorted(int u, int v) {
        // new node goes first if the list is empty or v is smaller than the first one
        if (head[u] == nullptr || v < head[u]->v) {
            head[u] = new Node(v, head[u]);
            return;
        }
        Node* p = head[u];
        // Stop one node before the insertion point. The same splice handles
        // both a gap between friends and an append at the tail.
        while (p->next != nullptr && p->next->v < v)
            p = p->next;
        p->next = new Node(v, p->next);
    }

    // O(V + E) when called for a whole component
    void dfsHelper(int u, bool visited[], bool print) const {
        visited[u] = true;
        if (print)
            cout << names[u] << " ";
        for (Node* p = head[u]; p != nullptr; p = p->next)
            if (!visited[p->v])
                dfsHelper(p->v, visited, print);
    }

    bool validStudent(int u) const {
        return u >= 0 && u < n;
    }

public:
    // O(V)
    FriendNetwork(int n, const string nm[]) {
        if (n < 0 || (n > 0 && nm == nullptr))
            throw invalid_argument("Provide names for a nonnegative student count");
        this->n = n;
        head = new Node*[n];
        names = new string[n];
        for (int i = 0; i < n; i++) {
            head[i] = nullptr;
            names[i] = nm[i];
        }
    }

    FriendNetwork(const FriendNetwork &) = delete;
    FriendNetwork &operator=(const FriendNetwork &) = delete;

    // O(V + E)
    ~FriendNetwork() {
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
    bool addFriendship(int u, int v) {
        if (!validStudent(u) || !validStudent(v) || u == v || areFriends(u, v))
            return false;
        insertSorted(u, v);
        insertSorted(v, u);
        return true;
    }

    // O(degree of u)
    bool areFriends(int u, int v) const {
        if (!validStudent(u) || !validStudent(v))
            return false;
        for (Node* p = head[u]; p != nullptr; p = p->next)
            if (p->v == v)
                return true;
        return false;
    }

    // O(degree of u)
    int friendCount(int u) const {
        if (!validStudent(u))
            return 0;
        int count = 0;
        for (Node* p = head[u]; p != nullptr; p = p->next)
            count++;
        return count;
    }

    // O(degree of u + degree of v), both lists are sorted so one pass is enough
    void mutualFriends(int u, int v) const {
        if (!validStudent(u) || !validStudent(v)) {
            cout << "Invalid student index.\n";
            return;
        }
        cout << "Mutual friends of " << names[u] << " and " << names[v] << ":";
        bool found = false;
        Node* a = head[u];
        Node* b = head[v];
        while (a != nullptr && b != nullptr) {
            if (a->v == b->v) {
                cout << " " << names[a->v];
                found = true;
                a = a->next;
                b = b->next;
            }
            // The smaller ID cannot match this or any later entry in the opposite list.
            else if (a->v < b->v) {
                a = a->next;
            }
            else {
                b = b->next;
            }
        }
        if (!found)
            cout << " none";
        cout << endl;
    }

    // O(V + E)
    void dfs(int start) const {
        if (!validStudent(start)) {
            cout << "Invalid student index.\n";
            return;
        }
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        dfsHelper(start, visited, true);
        cout << endl;
        delete[] visited;
    }

    // O(V + E), every vertex and every edge is looked at only once
    int countGroups() const {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;
        int groups = 0;
        for (int i = 0; i < n; i++) {
            // Each search marks one whole friendship group. A student with no friends still
            // starts a group of one.
            if (!visited[i]) {
                groups++;
                dfsHelper(i, visited, false);
            }
        }
        delete[] visited;
        return groups;
    }

    void display() const {
        for (int i = 0; i < n; i++) {
            cout << names[i] << " ->";
            for (Node* p = head[i]; p; p = p->next) cout << " " << names[p->v];
            cout << endl;
        }
    }
};

int main() {
    string nm[] = { "Ahmed", "Fatima", "Hassan", "Ayesha", "Usman", "Maryam", "Bilal", "Sana" };
    FriendNetwork g(8, nm);

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 2);
    g.addFriendship(1, 3);
    g.addFriendship(2, 4);
    g.addFriendship(3, 4);
    g.addFriendship(5, 6);
    g.display();

    cout << boolalpha;
    cout << endl << "addFriendship(1,0): " << g.addFriendship(1, 0) << " (already friends)" << endl;
    cout << "areFriends(3,4): " << g.areFriends(3, 4) << endl;
    cout << "areFriends(0,4): " << g.areFriends(0, 4) << endl;
    cout << "friendCount(1): " << g.friendCount(1) << endl;
    cout << "friendCount(7): " << g.friendCount(7) << endl;

    cout << "dfs(0): ";
    g.dfs(0);

    g.mutualFriends(0, 3);
    g.mutualFriends(1, 4);
    g.mutualFriends(0, 5);

    cout << "countGroups(): " << g.countGroups() << endl;

    g.addFriendship(4, 5);
    cout << "after addFriendship(4,5), countGroups(): " << g.countGroups() << endl;

    cout << "dfs(6): ";
    g.dfs(6);

    return 0;
}

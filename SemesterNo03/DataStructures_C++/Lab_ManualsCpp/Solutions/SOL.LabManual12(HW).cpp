#include <iostream>
#include <string>
using namespace std;

// Same node as task 2, one node per neighbour in a list
struct Node
{
    int v;
    Node* next;

    Node(int x, Node* n = nullptr) : v(x), next(n) {}
};

class LabNetwork
{
private:
    Node** head; // head[u] is the first neighbour of computer u
    int n; // number of computers
    int cables; // cables added so far
    string* names;

    // put v into the list of u so the list stays in ascending order
    // time: O(degree of u), which is at most O(V)
    void insertSorted(int u, int v)
    {
        Node* newNode = new Node(v);

        // new node goes first if the list is empty or v is the smallest
        if (head[u] == nullptr || v < head[u]->v)
        {
            newNode->next = head[u];
            head[u] = newNode;
            return;
        }

        Node* cur = head[u];
        while (cur->next != nullptr && cur->next->v < v)
            cur = cur->next;

        newNode->next = cur->next;
        cur->next = newNode;
    }

    // time: O(V + E)
    bool cycleDFS(int u, int parent, bool visited[]) const
    {
        visited[u] = true;

        for (Node* p = head[u]; p != nullptr; p = p->next)
        {
            if (!visited[p->v])
            {
                if (cycleDFS(p->v, u, visited))
                    return true;
            }
            else if (p->v != parent)
            {
                // seen already and it is not the cable we just came along,
                // so there is a second way to reach it
                return true;
            }
        }
        return false;
    }

    // plain DFS that only marks, nothing is printed
    // time: O(V + E)
    void markDFS(int u, bool visited[]) const
    {
        visited[u] = true;

        for (Node* p = head[u]; p != nullptr; p = p->next)
            if (!visited[p->v])
                markDFS(p->v, visited);
    }

public:
    // time: O(V)
    LabNetwork(int n, const string nm[])
    {
        this->n = n;
        cables = 0;
        head = new Node*[n];
        names = new string[n];

        for (int i = 0; i < n; i++)
        {
            head[i] = nullptr;
            names[i] = nm[i];
        }
    }

    // time: O(V + E)
    ~LabNetwork()
    {
        for (int i = 0; i < n; i++)
        {
            Node* cur = head[i];
            while (cur != nullptr)
            {
                Node* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
        delete[] head;
        delete[] names;
    }

    // time: O(V) because of the sorted insertion
    void addCable(int u, int v)
    {
        if (u < 0 || v < 0 || u >= n || v >= n || u == v)
        {
            cout << "Invalid cable (" << u << "," << v << ")" << endl;
            return;
        }

        insertSorted(u, v);
        insertSorted(v, u);
        cables++;
    }

    // time: O(1)
    int cableCount() const
    {
        return cables;
    }

    // the network can be in several parts so every unvisited vertex starts a new search
    // time: O(V + E)
    bool hasCycle() const
    {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;

        bool found = false;
        for (int i = 0; i < n && !found; i++)
        {
            if (!visited[i])
                found = cycleDFS(i, -1, visited);
        }

        delete[] visited;
        return found;
    }

    // time: O(V + E)
    bool isConnected() const
    {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;

        // Each cable works in both directions. If every computer is reachable from computer
        // zero, any pair can communicate through it.
        markDFS(0, visited);

        bool all = true;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
            {
                all = false;
                break;
            }
        }

        delete[] visited;
        return all;
    }

    // time: O(V + E)
    bool isTree() const
    {
        return isConnected() && !hasCycle();
    }

    // time: O(V + E)
    void unreachable() const
    {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;

        markDFS(0, visited);

        cout << "Not reachable from " << names[0] << ":";

        bool any = false;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
            {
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

// Think about it: can a network with exactly n - 1 cables still have a cycle?
// Yes, if it is not connected. Take network b (6 computers) and add the cable
// (4,5). It now has 5 cables, which is n - 1, but the loop PC1 - PC2 - Server
// is still there, and PC3, PC4, PC5 are cut off from the Server. The n - 1 rule
// only means a tree when the network is also connected. A connected network
// with n - 1 cables has to be a tree, but n - 1 cables alone is not enough.

int main()
{
    string nm[] = {"Server", "PC1", "PC2", "PC3", "PC4", "PC5"};
    LabNetwork a(6, nm);

    a.addCable(0, 1);
    a.addCable(0, 2);
    a.addCable(2, 3);
    a.addCable(2, 4);
    a.addCable(4, 5);

    cout << boolalpha;

    cout << "Network a" << endl;
    cout << a.cableCount() << endl;
    cout << a.hasCycle() << " " << a.isConnected() << " " << a.isTree() << endl;
    a.unreachable();

    a.addCable(3, 5);
    cout << a.cableCount() << endl;
    cout << a.hasCycle() << " " << a.isConnected() << " " << a.isTree() << endl;

    cout << endl;
    cout << "Network b" << endl;
    LabNetwork b(6, nm);
    b.addCable(0, 1);
    b.addCable(1, 2);
    b.addCable(0, 2);
    b.addCable(3, 4);

    cout << b.hasCycle() << " " << b.isConnected() << " " << b.isTree() << endl;
    b.unreachable();

    cout << endl;
    cout << "Network b with the extra cable (4,5)" << endl;
    b.addCable(4, 5);
    cout << b.cableCount() << " cables, " << b.hasCycle() << " " << b.isConnected() << " "
         << b.isTree() << endl;

    return 0;
}
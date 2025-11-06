// Lab 13, Task 3: Course Prerequisites (Topological Sort)

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <queue>
#include <string>
using namespace std;

// Same node as Lab 12, one course that is unlocked by the course owning the list
struct Node {
    int v;
    Node* next;
    Node(int val) : v(val), next(nullptr) {}
};

class CoursePlanner {
private:
    Node** head;  // list u = courses that need u (edges u -> v)
    int n;
    string* courses;
    void computeInDegree(int in[]) const;
    void checkIndex(int index) const;

public:
    CoursePlanner(int n, const string nm[]);
    ~CoursePlanner();
    CoursePlanner(const CoursePlanner &) = delete;
    CoursePlanner &operator=(const CoursePlanner &) = delete;
    void addPrereq(int u, int v);
    void printPrereqs(int v) const;
    bool studyOrder() const;
    int semesterPlan() const;
};

// Time: O(V) to make the empty lists and copy the names
CoursePlanner::CoursePlanner(int n, const string nm[]) : n(n) {
    if (n < 0 || (n > 0 && nm == nullptr))
        throw invalid_argument("Provide names for a nonnegative course count");

    auto newHeads = make_unique<Node*[]>(n);
    auto newCourses = make_unique<string[]>(n);
    for (int i = 0; i < n; i++)
        newCourses[i] = nm[i];
    head = newHeads.release();
    courses = newCourses.release();
}

void CoursePlanner::checkIndex(int index) const {
    if (index < 0 || index >= n)
        throw out_of_range("Course index is outside the catalog");
}

// Time: O(V + E), every node is deleted once
CoursePlanner::~CoursePlanner() {
    for (int i = 0; i < n; i++) {
        Node* cur = head[i];
        while (cur != nullptr) {
            Node* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
    delete[] head;
    delete[] courses;
}

// Directed edge u -> v, so v goes only into the list of u (kept ascending)
// Time: O(deg(u))
void CoursePlanner::addPrereq(int u, int v) {
    checkIndex(u);
    checkIndex(v);
    Node* prev = nullptr;
    Node* cur = head[u];
    while (cur != nullptr && cur->v < v) {
        prev = cur;
        cur = cur->next;
    }
    if (cur != nullptr && cur->v == v) return;  // edge already exists
    Node* fresh = new Node(v);
    fresh->next = cur;
    if (prev != nullptr) prev->next = fresh;
    else head[u] = fresh;
}

// Counts how many prerequisites each course has
// Time: O(V + E), Space: O(1) extra since the caller gives the array
void CoursePlanner::computeInDegree(int in[]) const {
    for (int i = 0; i < n; i++) in[i] = 0;
    for (int u = 0; u < n; u++) {
        for (Node* p = head[u]; p != nullptr; p = p->next) {
            in[p->v]++;
        }
    }
}

// Prints every u that has an edge u -> v, or "none" when there is no prerequisite
// Time: O(V + E) because we look through all the lists
void CoursePlanner::printPrereqs(int v) const {
    checkIndex(v);
    cout << "Before " << courses[v] << ":";
    bool found = false;
    for (int u = 0; u < n; u++) {
        for (Node* p = head[u]; p != nullptr; p = p->next) {
            if (p->v == v) {
                cout << " " << courses[u];
                found = true;
                break;  // lists are sorted and have no duplicates
            }
        }
    }
    if (!found) cout << " none";
    cout << endl;
}

// Kahn's algorithm, prints one valid order or reports a cycle
// Time: O(V + E), Space: O(V) for the in-degree array and the queue
bool CoursePlanner::studyOrder() const {
    vector<int> in(n);
    computeInDegree(in.data());

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (in[i] == 0) q.push(i);  // index order, so ties are broken by index
    }

    string order = "";
    int count = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order += " " + courses[u];
        count++;
        // Each outgoing edge satisfies one prerequisite. Only the transition
        // to zero makes the dependent course eligible for the queue.
        for (Node* p = head[u]; p != nullptr; p = p->next) {
            in[p->v]--;
            if (in[p->v] == 0) q.push(p->v);
        }
    }


    // A cycle can leave unrelated courses ready to study. Check the full count before printing
    // their partial order as a complete plan.
    if (count < n) {
        cout << "Not possible: the prerequisites have a cycle" << endl;
        return false;
    }
    cout << "Order:" << order << endl;
    return true;
}

// Same as Kahn's but one whole level at a time, each level is one semester
// Time: O(V + E), Space: O(V) for the in-degree array, queue and the text
int CoursePlanner::semesterPlan() const {
    vector<int> in(n);
    computeInDegree(in.data());

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (in[i] == 0) q.push(i);
    }

    string plan = "";
    int semesters = 0;
    int placed = 0;
    while (!q.empty()) {
        // Snapshot the queue so courses unlocked in this round wait for the next semester.
        int size = q.size();  // courses that can be taken this semester
        semesters++;
        plan += "Semester " + to_string(semesters) + ":";
        for (int i = 0; i < size; i++) {
            int u = q.front();
            q.pop();
            plan += " " + courses[u];
            placed++;
            for (Node* p = head[u]; p != nullptr; p = p->next) {
                in[p->v]--;
                if (in[p->v] == 0) q.push(p->v);
            }
        }
        plan += "\n";
    }


    if (placed < n) return -1;  // cycle, so print nothing
    cout << plan;
    return semesters;
}


int main() 
{
    string nm[] = {"PF", "OOP", "DISC", "DS", "ALGO", "DB", "OS", "AI"};
    CoursePlanner c(8, nm);

    c.addPrereq(0, 1);
    c.addPrereq(1, 3);
    c.addPrereq(2, 3);
    c.addPrereq(3, 4);
    c.addPrereq(3, 5);
    c.addPrereq(3, 6);
    c.addPrereq(4, 7);
    c.addPrereq(2, 4);

    cout << "printPrereqs(4):" << endl;
    c.printPrereqs(4);

    cout << endl << "printPrereqs(0):" << endl;
    c.printPrereqs(0);

    cout << endl << "studyOrder():" << endl;
    c.studyOrder();

    cout << endl << "semesterPlan():" << endl;
    int s = c.semesterPlan();
    cout << "returns " << s << endl;

    // Now AI before OOP creates a cycle
    c.addPrereq(7, 1);

    cout << endl << "after addPrereq(7,1)" << endl;
    cout << "studyOrder():" << endl;
    c.studyOrder();

    cout << endl << "semesterPlan():" << endl;
    cout << "returns " << c.semesterPlan() << endl;

    return 0;
}

#include <iostream>
#include <string>
using namespace std;

template <typename T>
class MinHeap
{
private:
    T *arr;
    int currSize;
    int capacity;

    inline int parent(int i) const
    {
        return (i - 1) / 2;
    }

    inline int left(int i) const
    {
        return 2 * i + 1;
    }

    inline int right(int i) const
    {
        return 2 * i + 2;
    }

    // O(log n)
    void heapifyUp(int idx)
    {
        // Check the index first. The root has no parent to compare against.
        while (idx > 0 && arr[idx] < arr[parent(idx)])
        {
            T temp = arr[idx];
            arr[idx] = arr[parent(idx)];
            arr[parent(idx)] = temp;
            idx = parent(idx);
        }
    }

    // O(log n)
    void heapifyDown(int idx)
    {
        while (true)
        {
            int smallest = idx;
            int l = left(idx);
            int r = right(idx);
            if (l < currSize && arr[l] < arr[smallest])
                smallest = l;
            // Compare the right child with the best candidate so far to avoid passing over a
            // smaller left child.
            if (r < currSize && arr[r] < arr[smallest])
                smallest = r;
            if (smallest == idx)
                break;
            T temp = arr[idx];
            arr[idx] = arr[smallest];
            arr[smallest] = temp;
            idx = smallest;
        }
    }

public:
    MinHeap(int capacity) : currSize(0), capacity(capacity)
    {
        arr = new T[capacity];
    }

    ~MinHeap()
    {
        delete[] arr;
    }

    // A shallow copy would give two destructors the same backing array.
    MinHeap(const MinHeap &) = delete;
    MinHeap &operator=(const MinHeap &) = delete;

    // O(1)
    bool isEmpty() const
    {
        return currSize == 0;
    }

    bool isFull() const
    {
        return currSize == capacity;
    }

    int size() const
    {
        return currSize;
    }

    // O(log n)
    bool insert(const T &value)
    {
        if (isFull())
            return false;
        // The insertion starts at the next leaf. Only the path toward the root can violate the
        // minimum property.
        arr[currSize] = value;
        heapifyUp(currSize);
        currSize++;
        return true;
    }

    // O(log n)
    bool removeMin(T &out)
    {
        if (isEmpty())
            return false;
        // Copy the minimum out before reusing the root slot for the last element.
        out = arr[0];
        arr[0] = arr[currSize - 1];
        currSize--;
        // A single removal can empty the heap. In that case there is no replacement root to
        // repair.
        if (!isEmpty())
            heapifyDown(0);
        return true;
    }

    // O(n)
    void buildHeap(const T arr_in[], int n)
    {
        for (int i = 0; i < n; i++)
            arr[i] = arr_in[i];
        currSize = n;
        // Leaves already satisfy the heap property. Visiting parents in reverse order ensures
        // each child subtree is a heap before its parent is repaired.
        for (int i = parent(n - 1); i >= 0; i--)
            heapifyDown(i);
    }

    // O(log n)
    void heapify(int i)
    {
        heapifyDown(i);
    }

    void print() const
    {
        for (int i = 0; i < currSize; i++)
            cout << arr[i] << " ";
        cout << endl;
    }
};

// O(n log n): buildHeap is O(n) and n removeMin calls cost O(log n) each
template <typename T>
void heapSort(T arr[], int n)
{
    MinHeap<T> heap(n);
    heap.buildHeap(arr, n);
    // Each extraction returns the next smallest value. The separate heap lets the output
    // overwrite the original input.
    for (int i = 0; i < n; i++)
    {
        T value;
        heap.removeMin(value);
        arr[i] = value;
    }
}

class Student
{
public:
    int rollNo;
    double cgpa;

    Student(int r = 0, double g = 0.0) : rollNo(r), cgpa(g) {}

    bool operator<(const Student &other) const
    {
        // Reverse the grade comparison so the highest CGPA leaves the min-heap first. Ties
        // favor smaller roll numbers.
        if (cgpa != other.cgpa)
            return cgpa > other.cgpa;
        return rollNo < other.rollNo;
    }
};

class TextClass
{
public:
    string id;
    unsigned freq;

    TextClass(const string &s = "", unsigned f = 0) : id(s), freq(f) {}
};

struct Node
{
    string id;
    unsigned freq;
    int order;
    Node *left, *right;

    Node(string i, unsigned f, int o) : id(i), freq(f), order(o), left(nullptr), right(nullptr)
    {
    }
};

struct NodeItem
{
    Node *ptr;

    NodeItem(Node *p = nullptr) : ptr(p) {}

    bool operator<(const NodeItem &o) const
    {
        if (ptr->freq != o.ptr->freq)
            return ptr->freq < o.ptr->freq;
        // Break frequency ties by creation order for deterministic heap comparisons.
        return ptr->order < o.ptr->order;
    }
};

// O(n log n)
Node *buildHuffman(const TextClass arr[], int n)
{
    MinHeap<NodeItem> heap(n);
    for (int i = 0; i < n; i++)
        heap.insert(NodeItem(new Node(arr[i].id, arr[i].freq, i)));

    int nextOrder = n;
    // Removing two subtrees and inserting one reduces the heap size by one per merge.
    while (heap.size() > 1)
    {
        NodeItem first, second;
        heap.removeMin(first);
        heap.removeMin(second);
        Node *parent = new Node("", first.ptr->freq + second.ptr->freq, nextOrder++);
        // The first extracted subtree becomes the zero branch when printCodes walks the
        // finished tree.
        parent->left = first.ptr;
        parent->right = second.ptr;
        heap.insert(NodeItem(parent));
    }

    NodeItem rootItem;
    heap.removeMin(rootItem);
    return rootItem.ptr;
}

// O(n)
void printCodes(Node *root, const string &code)
{
    if (root == nullptr)
        return;
    if (root->left == nullptr && root->right == nullptr)
    {
        // A one-symbol tree has no edges, so its sole symbol is assigned the bit 0.
        cout << root->id << " " << (code.empty() ? "0" : code) << " " << root->freq << endl;
        return;
    }
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

// O(n)
void freeTree(Node *root)
{
    if (root == nullptr)
        return;
    // Release both subtrees before deleting the parent that owns their links.
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void runHuffman(const TextClass arr[], int n)
{
    Node *root = buildHuffman(arr, n);
    printCodes(root, "");
    freeTree(root);
}

void printInts(const int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i];
        if (i != n - 1)
            cout << " ";
    }
    cout << endl;
}

void sortAndPrint(int arr[], int n)
{
    heapSort(arr, n);
    printInts(arr, n);
}

void task1()
{
    cout << endl << "Task 1: Template MinHeap" << endl;
    MinHeap<int> h(10);
    int data[] = {9, 4, 7, 1, 8, 2};
    h.buildHeap(data, 6);
    cout << "heap: ";
    h.print();

    cout << "removed: ";
    for (int i = 0; i < 3; i++)
    {
        int x;
        h.removeMin(x);
        cout << x << " ";
    }
    cout << endl;

    cout << "heap: ";
    h.print();

    h.insert(3);
    cout << "heap: ";
    h.print();

    MinHeap<int> small(2);
    cout << boolalpha;
    cout << "insert 1 returns " << small.insert(1) << endl;
    cout << "insert 2 returns " << small.insert(2) << endl;
    cout << "insert 3 returns " << small.insert(3) << " (heap full)" << endl;

    MinHeap<int> empty(5);
    int y;
    cout << "removeMin on empty heap returns " << empty.removeMin(y) << endl;
}

void task2a()
{
    cout << endl << "Task 2 Part (a): heapSort" << endl;
    int a1[] = {5, 2, 9, 1, 5, 6};
    int a2[] = {3, 2, 1};
    int a3[] = {7};
    int a4[] = {1, 2, 3, 4};
    int a5[] = {1, 2, 3, 4, 5};
    int a6[] = {5, 4, 3, 2, 1};
    int a7[] = {4, 4, 4, 4};
    sortAndPrint(a1, 6);
    sortAndPrint(a2, 3);
    sortAndPrint(a3, 1);
    sortAndPrint(a4, 4);
    cout << "Already sorted: ";
    sortAndPrint(a5, 5);
    cout << "Reverse order: ";
    sortAndPrint(a6, 5);
    cout << "All equal: ";
    sortAndPrint(a7, 4);
}

void task2b()
{
    cout << endl << "Task 2 Part (b): Students in merit order" << endl;
    Student list[] = {Student(101, 3.2), Student(102, 3.9), Student(103, 3.5),
                      Student(104, 3.9), Student(105, 2.8)};
    int n = 5;

    MinHeap<Student> heap(n);
    for (int i = 0; i < n; i++)
        heap.insert(list[i]);

    cout << "Merit order (heap):" << endl;
    Student s;
    while (heap.removeMin(s))
        cout << s.rollNo << " (" << s.cgpa << ")" << endl;

    heapSort(list, n);
    cout << "Merit order (heapSort):" << endl;
    for (int i = 0; i < n; i++)
        cout << list[i].rollNo << " (" << list[i].cgpa << ")" << endl;
}

void task3()
{
    cout << endl << "Task 3: Huffman Coding" << endl;
    TextClass ex1[] = {TextClass("a", 5),  TextClass("b", 9),  TextClass("c", 12),
                       TextClass("d", 13), TextClass("e", 16), TextClass("f", 45)};
    TextClass ex2[] = {TextClass("x", 7)};
    TextClass ex3[] = {TextClass("A", 1), TextClass("B", 1), TextClass("C", 2),
                       TextClass("D", 4)};

    cout << "Example 1" << endl;
    runHuffman(ex1, 6);
    cout << "Example 2" << endl;
    runHuffman(ex2, 1);
    cout << "Example 3" << endl;
    runHuffman(ex3, 4);

    unsigned total = 5 * 4 + 9 * 4 + 12 * 3 + 13 * 3 + 16 * 3 + 45 * 1;
    cout << "Huffman bits for example 1: " << total << endl;
    cout << "Fixed 3 bit encoding: 300" << endl;
}

int readChoice()
{
    int value;
    cout << "Enter choice: ";
    while (!(cin >> value))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "That was not a number, try again: ";
    }
    return value;
}

int main()
{
    int choice;
    do
    {
        cout << endl << "Lab 10: Heaps and Huffman Coding" << endl;
        cout << "1. Task 1: Template MinHeap" << endl;
        cout << "2. Task 2 (a): heapSort" << endl;
        cout << "3. Task 2 (b): Students in merit order" << endl;
        cout << "4. Task 3: Huffman Coding" << endl;
        cout << "0. Exit" << endl;
        choice = readChoice();

        switch (choice)
        {
            case 1:
                task1();
                break;
            case 2:
                task2a();
                break;
            case 3:
                task2b();
                break;
            case 4:
                task3();
                break;
            case 0:
                cout << "Goodbye" << endl;
                break;
            default:
                cout << "Invalid choice, try again" << endl;
        }
    } while (choice != 0);
    return 0;
}
#include <iostream>
using namespace std;

class SinglyLinkedList
{
    struct Node
    {
        int data;
        Node *next = nullptr;
    };

    Node *head = nullptr;
    Node *tail = nullptr;

public:
    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList &) = delete;
    SinglyLinkedList &operator=(const SinglyLinkedList &) = delete;

    ~SinglyLinkedList()
    {
        while (head != nullptr)
        {
            Node *next = head->next;
            delete head;
            head = next;
        }
    }

    void Push_Front(int data)
    {
        head = new Node{data, head};
        if (tail == nullptr)
            tail = head;
    }

    // Link through tail when the list has nodes. The first node becomes both endpoints.
    void Push_Back(int data)
    {
        Node *newNode = new Node{data};
        if (tail != nullptr)
            tail->next = newNode;
        else
            head = newNode;
        tail = newNode;
    }

    // This O(n) variant traverses the nodes before appending.
    void Push_Back_Linear(int data)
    {
        if (head == nullptr)
        {
            Push_Back(data);
            return;
        }

        // This variant scans from the head on each append. Repeating it n times costs
        // quadratic time even though Push_Back can use tail directly.
        Node *last = head;
        while (last->next != nullptr)
            last = last->next;
        last->next = new Node{data};
        tail = last->next;
    }

    void Print_List() const
    {
        for (const Node *node = head; node != nullptr; node = node->next)
            cout << node->data << " -> ";
        cout << "NULL\n";
    }
};

int main()
{
    SinglyLinkedList list;
    list.Push_Back(10);
    list.Push_Back_Linear(20);
    list.Push_Back(30);
    list.Push_Front(10);
    list.Push_Front(20);
    list.Push_Front(30);
    list.Print_List();
}

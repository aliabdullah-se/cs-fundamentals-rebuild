#include <iostream>
#include <string>
using namespace std;

class SinglyCircularLinkedList
{
    struct Node
    {
        string data;
        Node *next;
    };

    Node *head = nullptr;
    Node *tail = nullptr;

public:
    SinglyCircularLinkedList() = default;
    SinglyCircularLinkedList(const SinglyCircularLinkedList &) = delete;
    SinglyCircularLinkedList &operator=(const SinglyCircularLinkedList &) = delete;

    ~SinglyCircularLinkedList()
    {
        if (tail != nullptr)
            tail->next = nullptr;
        while (head != nullptr)
        {
            Node *next = head->next;
            delete head;
            head = next;
        }
    }

    void push_front(const string &value)
    {
        Node *node = new Node{value, head};
        if (tail == nullptr)
            tail = node;
        head = node;
        tail->next = head;
    }

    void push_back(const string &value)
    {
        if (head == nullptr)
        {
            push_front(value);
            return;
        }

        // Link the new tail back to head before moving the tail pointer.
        tail->next = new Node{value, head};
        tail = tail->next;
    }

    void pop_front()
    {
        if (head == nullptr)
        {
            cout << "List is empty.\n";
            return;
        }

        Node *oldHead = head;
        if (head == tail)
            head = tail = nullptr;
        else
        {
            head = head->next;
            // The tail still points at the old head. Redirect it before freeing that node so a
            // full traversal returns to the new head.
            tail->next = head;
        }
        delete oldHead;
    }

    void pop_back()
    {
        if (head == tail)
        {
            pop_front();
            return;
        }

        Node *previous = head;
        while (previous->next != tail)
            previous = previous->next;
        delete tail;
        tail = previous;
        tail->next = head;
    }

    // Positions are zero-based. The position immediately after the tail appends.
    void insertAt(const string &value, int position)
    {
        if (position == 0)
        {
            push_front(value);
            return;
        }

        Node *previous = head;
        int index = 1;
        while (previous != nullptr && previous != tail && index < position)
        {
            previous = previous->next;
            ++index;
        }
        if (previous == nullptr || index != position)
        {
            cout << "Invalid position.\n";
            return;
        }

        if (previous == tail)
            push_back(value);
        else
            previous->next = new Node{value, previous->next};
    }

    int search_list(const string &value) const
    {
        if (head == nullptr)
            return -1;

        int index = 0;
        const Node *node = head;
        do
        {
            if (node->data == value)
                return index;
            node = node->next;
            ++index;
        } while (node != head);
        return -1;
    }

    void print_list() const
    {
        if (head == nullptr)
        {
            cout << "List is empty.\n";
            return;
        }

        const Node *node = head;
        do
        {
            cout << node->data << " -> ";
            node = node->next;
        } while (node != head);
        cout << "HEAD\n";
    }
};

int main()
{
    SinglyCircularLinkedList list;
    list.push_front("Ali");
    list.push_front("Ahmed");
    list.push_front("Abdullah");
    list.push_back("Hiba");
    list.push_back("Tahreem");
    list.push_back("Sana");
    list.print_list();

    list.pop_front();
    list.pop_back();
    list.insertAt("Amir", 3);
    list.print_list();
    cout << "Ali is at index " << list.search_list("Ali") << '\n';
    return 0;
}

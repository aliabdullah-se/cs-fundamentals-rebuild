// Select demo 1, 2, or 3 with -DLINKED_LIST_DEMO=N. The default is the latest implementation.
#ifndef LINKED_LIST_DEMO
#define LINKED_LIST_DEMO 3
#endif

#if LINKED_LIST_DEMO == 1
#include <iostream>
using namespace std;

class SinglyLinkedList
{

    class Node
    {
    public:
        int data;
        Node *next;

        Node()
        {
            data = 0;
            next = NULL;
        }

        Node(int data)
        {
            this->data = data;
            next = NULL;
        }
    };

private:
    Node *head;
    Node *tail;

public:
    SinglyLinkedList()
    {
        head = tail = NULL;
    }

    void push_front(int data) // O(1)
    {
        Node *newNode = new Node(data);
        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            newNode->next = head;
            head = newNode;
        }
    }

    void push_back(int data) // O(n)
    {
        Node *newNode = new Node(data);

        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            // This variant searches from head to demonstrate a linear-time append.
            Node *temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }

    void pop_front(int target)
    {
        if (head == NULL)
        {
            cout << "List is Empty " << endl;
            return;
        }
        Node *temp = head;
        head = head->next;
        temp->next = NULL;

        delete temp;
    }

    void pop_back()
    {
        Node *temp = head;
        if (head == NULL)
        {
            cout << "Empty Nothing to delete" << endl;
        }
        else
        {
            while (temp->next->next != NULL)
            {
                temp = temp->next;
            }
            delete temp;
        }
    }

    void print_list()
    {
        if (head == NULL)
        {
            cout << "List is Empty" << endl;
        }
        else
        {
            Node *temp = head;

            while (temp != NULL)
            {
                cout << temp->data << " -> ";
                temp = temp->next;
            }
        }
        cout << " NULL" << endl;
    }
};

int main()
{

    ios::sync_with_stdio(false);
    cin.tie(NULL);

    SinglyLinkedList li;
    li.push_front(20);
    li.push_front(30);
    li.print_list();

    return 0;
}

#elif LINKED_LIST_DEMO == 2

// A second implementation using both head and tail pointers.

#include <iostream>
using namespace std;

class LinkedList
{

    class Node
    {
    public:
        int data;
        Node *next;

        Node()
        {
            data = 0;
            next = NULL;
        }

        Node(int data, Node *next = NULL)
        {
            this->data = data;
            this->next = next;
        }
    };

    Node *head;
    Node *tail;

public:
    LinkedList()
    {
        head = tail = NULL;
    }

    void push_front(int data)
    {
        Node *newNode = new Node(data);
        if (head == NULL)
        {
            head = tail = newNode;
            return;
        }
        else
        {
            newNode->next = head;
            head = newNode;
        }
    }

    void push_back(int data)
    {
        Node *newNode = new Node(data);
        if (head == NULL)
        {
            head = tail = newNode;
            return;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void pop_front()
    {
        if (head == NULL)
        {
            cout << "LL is Empty \n" << endl;
        }
    }

    void print_list()
    {
        if (head == NULL)
        {
            cout << head->data;
        }
        Node *curr = head;
        while (curr != tail)
        {
            cout << curr->data << " -> ";
            curr = curr->next;
        }
        cout << "NULL" << endl;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    return 0;
}

#elif LINKED_LIST_DEMO == 3

// The latest implementation adds insertion, removal, and search.

#include <iostream>
using namespace std;

class SinglyLinkedList // Singly Linked List Wrapper Implementation
{
public:
    class node // Node Class Wrapper Implementation
    {
    public:
        int data;
        node *next;

        node()
        {
            data = 0;
            next = NULL;
        }

        node(int data)
        {
            this->data = data;
            next = NULL;
        }
    };

    node *head;
    node *tail;

    SinglyLinkedList()
    {
        head = NULL;
        tail = NULL;
    }

    // Insert before the current head.

    void push_front(int value) // O(1)
    {
        node *front = new node(value);

        if (head == NULL)
        {
            head = front;
            tail = front;
            return;
        }
        else
        {
            front->next = head;
            head = front;
        }
    }

    // This variant walks from the head to the last node.

    void push_back_test(int value) // O(n)
    {
        if (head == NULL)
        {
            push_back(value);
            return;
        }

        node *last = head;
        while (last->next != NULL)
            last = last->next;
        last->next = new node(value);
        tail = last->next;
    }

    // The tail pointer makes this append constant time.

    void push_back(int value) // O(1) assuming the tail ptr
    {
        node *rear = new node(value);

        if (head == NULL)
        {
            head = rear;
            tail = rear;
            return;
        }
        else
        {
            tail->next = rear;
            tail = rear;
        }
    }

    void pop_front()
    {
        if (head == NULL)
        {
            cout << "List is Empty" << endl;
            return;
        }
        if (head == tail)
        {
            delete head;
            head = NULL;
            tail = NULL;
            return;
        }
        else
        {
            node *temp = head;
            head = head->next;
            temp->next = NULL;
            delete temp;
        }
    }

    void pop_back()
    {
        if (head == NULL)
        {
            cout << "List is Empty" << endl;
            return;
        }
        if (head == tail)
        {
            delete head;
            head = NULL;
            tail = NULL;
            return;
        }

        else
        {
            node *temp = head;
            // Stop one node short of the tail. A singly linked node has no link back to its
            // predecessor once the walk reaches the end.
            while (temp->next != tail)
            {
                temp = temp->next;
            }
            temp->next = NULL;
            delete tail;
            tail = temp;
        }
    }

    // Positions start at one. The position immediately after the tail appends.
    void insertAt(int value, int pos)
    {
        if (pos < 1)
        {
            cout << "Position must be greater than zero.\n";
            return;
        }
        if (pos == 1)
        {
            push_front(value);
            return;
        }

        node *previous = head;
        for (int index = 2; index < pos && previous != NULL; ++index)
            previous = previous->next;
        if (previous == NULL)
        {
            cout << "Position is past the end of the list.\n";
            return;
        }
        if (previous == tail)
        {
            push_back(value);
            return;
        }

        node *insertion = new node(value);
        insertion->next = previous->next;
        previous->next = insertion;
    }

    // Search for the first matching value.

    int search(int key)
    {
        node *temp = head;
        while (temp != NULL)
        {
            if (temp->data == key)
                return temp->data;
            temp = temp->next;
        }
        return -1;
    }

    void print_list()
    {
        node *temp = head;
        while (temp != NULL)
        {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL ";
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // Build a list and demonstrate its operations.
    SinglyLinkedList L1;

    L1.push_front(10);
    L1.push_back(20);
    L1.push_front(30);
    L1.push_front(40);
    L1.push_back(90);
    L1.push_back(100);
    L1.print_list();

    cout << endl;

    L1.pop_front();
    L1.pop_back();

    L1.print_list();

    cout << endl;

    L1.insertAt(999, 3);

    L1.print_list();

    cout << endl;

    // Search for the value inserted above.
    int searchedValue = L1.search(999);

    if (searchedValue == -1)
    {
        cout << "Data Not found" << endl;
    }
    else
    {
        cout << "Data Found in linked list" << endl;
    }

    return 0;
}

#else
#error LINKED_LIST_DEMO must be 1, 2, or 3
#endif

/* Draft for a separate multilevel doubly linked list.
Node *flattenList(Node *head)
{
    if (head == NULL)
    {
        return NULL;
    }
    Node *temp = head;
    while (temp != NULL)
    {
        if (temp->child != NULL)
        {
            Node *temp2 = temp->next;
            temp->next = flattenList(temp->child);
            temp->next->prev = temp;
            temp->child = NULL;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            if (temp2 != NULL)
            {
                temp->next = temp2;
                temp2->prev = temp;
            }
        }
        temp = temp->next;
    }
    return head;
}
*/

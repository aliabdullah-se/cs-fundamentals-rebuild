#include <iostream>
#include <optional>

class DoublyLinkedList
{
    struct Node
    {
        int value;
        Node *previous;
        Node *next;
    };

    Node *head = nullptr;
    Node *tail = nullptr;

public:
    DoublyLinkedList() = default;
    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    void pushFront(int value)
    {
        Node *front = new Node{value, nullptr, head};
        if (head != nullptr)
            head->previous = front;
        else
            tail = front;
        head = front;
    }

    void pushBack(int value)
    {
        // Save the old tail as the new node's predecessor before replacing tail. An empty
        // deque also needs its head set to this node.
        Node *back = new Node{value, tail, nullptr};
        if (tail != nullptr)
            tail->next = back;
        else
            head = back;
        tail = back;
    }

    std::optional<int> popFront()
    {
        if (head == nullptr)
            return std::nullopt;
        // The new head has no predecessor. Removing the sole node also clears tail.
        Node *removed = head;
        head = head->next;
        if (head != nullptr)
            head->previous = nullptr;
        else
            tail = nullptr;
        const int value = removed->value;
        delete removed;
        return value;
    }

    std::optional<int> popBack()
    {
        if (tail == nullptr)
            return std::nullopt;
        Node *removed = tail;
        tail = tail->previous;
        if (tail != nullptr)
            tail->next = nullptr;
        else
            head = nullptr;
        const int value = removed->value;
        delete removed;
        return value;
    }

    void print(bool reverse = false) const
    {
        for (const Node *node = reverse ? tail : head; node != nullptr;
             node = reverse ? node->previous : node->next)
            std::cout << ' ' << node->value;
        std::cout << '\n';
    }

    ~DoublyLinkedList()
    {
        while (head != nullptr)
            popFront();
    }
};

int main()
{
    DoublyLinkedList list;
    list.pushBack(20);
    list.pushFront(10);
    list.pushBack(30);
    std::cout << "Forward:";
    list.print();
    std::cout << "Backward:";
    list.print(true);

    list.popFront();
    list.popBack();
    std::cout << "After removing both ends:";
    list.print();
    return 0;
}

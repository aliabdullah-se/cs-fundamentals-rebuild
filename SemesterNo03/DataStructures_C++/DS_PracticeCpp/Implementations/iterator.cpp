#include <iostream>

struct Node
{
    int data;
    Node *next;
};

class Iterator
{
    Node *ptr;

public:
    explicit Iterator(Node *node = nullptr) : ptr(node) {}

    int &operator*() const
    {
        return ptr->data;
    }

    Iterator &operator++()
    {
        ptr = ptr->next;
        return *this;
    }

    bool operator==(const Iterator &other) const
    {
        // Two nodes can store the same value at different positions. Comparing addresses also
        // lets two end iterators compare equal without dereferencing them.
        return ptr == other.ptr;
    }

    bool operator!=(const Iterator &other) const
    {
        return !(*this == other);
    }
};

struct NodeRange
{
    Node *head;

    Iterator begin() const { return Iterator(head); }
    // Advancing past the last node reaches the same null position as this sentinel.
    Iterator end() const { return Iterator(); }
};

int main()
{
    Node third{30, nullptr};
    Node second{20, &third};
    Node first{10, &second};
    const NodeRange list{&first};

    for (int &value : list)
        value *= 2;
    for (int value : list)
        std::cout << value << '\n';
}

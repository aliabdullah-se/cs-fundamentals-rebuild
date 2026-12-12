#include <iostream>
using namespace std;

class SinlgyLinkedList
{
    class Node
    {
    int data;
    node* next;

    node()
    {
        data = 0;
        next = NULL;
    }

    node(int data)
    {
        this -> data = data;
        next = NULL;
    }

    };

private:

Node* head;
Node* tail;

public:
SinlgyLinkedList()
{
    head = tail = NULL;
}

void Push_Front(int data)
{
    Node* newNode = new node(data);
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



};




int main() {
    // your code here
    return 0;
}
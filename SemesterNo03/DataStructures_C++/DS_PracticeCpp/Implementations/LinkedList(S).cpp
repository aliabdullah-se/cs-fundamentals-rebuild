#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class SinlgyLinkedList
{
    class Node
    {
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
    SinlgyLinkedList()
    {
        head = tail = NULL;
    }

    void Push_Front(int data)
    {
        Node *newNode = new node(data);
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

    void Push_Back(int data)
    {
        Node *newNode = new node(data);
        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void Push_Back(int data) // O(n)
    {
        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            Node *temp = head;
            while (head->next != NULL)
            {
                temp = temp->next;
            }
            temp = newNode;
        }
    }

    // Print List ()
    void Print_List(int data)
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
        cout<< " NULL " << endl;
    }
};

int main()
{
   ios_base::sync_with_stdio(false);
   cin.tie(NULL);

   SinlgyLinkedList L1;
   L1.Push_Back(10);
   L1.Push_Back(20);
   L1.Push_Back(30);
   L1.Push_Front(10);
   L1.Push_Front(20);
   L1.Push_Front(30);

   cout<<"Printing the Singly List "<<endl;

   L1.Print_List();

   system("pause");
    return 0;
}
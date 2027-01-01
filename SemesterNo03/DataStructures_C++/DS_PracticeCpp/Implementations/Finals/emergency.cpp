#include <iostream>
using namespace std;

class AVL
{
private:
    struct node
    {
        int data;
        node *left;
        node *right;
        int height;

        node(int x)
        {
            data = x;
            left = right = NULL;
            height = 1
        }
    };

public:
    node *root;
    AVL()
    {
        root = NULL;
    }
    int height(node *temp)
    {
        if (temp == NULL)
            return 0;
        return temp->height;
    }
    int max(int a, int b)
    {
        (a > b) ? return a : return b;
    }
    node* rightRotation(node *x)
    {

    }
    node* leftRotation(node* x)
    {

    }
    int getBalanceFactor(node* temp)
    {
        if(temp == NULL)
        return 0;
        return height(temp->left) - height(temp->right);
    }
};

int main()
{

    return 0;
}
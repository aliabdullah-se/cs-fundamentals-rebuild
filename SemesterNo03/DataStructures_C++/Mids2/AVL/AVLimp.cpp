
#include <iostream>
#include <algorithm>
using namespace std;

// =======================================
// 1. NODE CLASS
// =======================================

class Node
{
public:
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int data)
    {
        this->data = data;
        height = 1;
        left = right = NULL;
    }
};


// =======================================
// 2. AVL CLASS
// =======================================

class AVL
{
private:
    Node* root;

    // -----------------------------------
    // HEIGHT FUNCTIONS
    // -----------------------------------

    int getHeight(Node* r)
    {
        return (r == NULL) ? 0 : r->height;
    }

    void updateHeight(Node* r)
    {
        if (r == NULL)
            return;

        r->height = max(
            getHeight(r->left),
            getHeight(r->right)
        ) + 1;
    }

    int getBalanceFactor(Node* r)
    {
        if (r == NULL)
            return 0;

        return getHeight(r->left)
             - getHeight(r->right);
    }


    // -----------------------------------
    // RIGHT ROTATION (LL CASE)
    // -----------------------------------

    Node* rotateRight(Node* k)
    {
        Node* y = k->left;
        Node* temp = y->right;

        // Change pointers
        y->right = k;
        k->left = temp;

        // Update lower node first
        updateHeight(k);
        updateHeight(y);

        // Return new subtree root
        return y;
    }


    // -----------------------------------
    // LEFT ROTATION (RR CASE)
    // -----------------------------------

    Node* rotateLeft(Node* k)
    {
        Node* y = k->right;
        Node* temp = y->left;

        // Change pointers
        y->left = k;
        k->right = temp;

        // Update lower node first
        updateHeight(k);
        updateHeight(y);

        // Return new subtree root
        return y;
    }


    // -----------------------------------
    // BALANCING FUNCTION
    // -----------------------------------

    Node* balance(Node* r)
    {
        if (r == NULL)
            return NULL;

        // Recalculate height
        updateHeight(r);

        int bf = getBalanceFactor(r);

        // RIGHT HEAVY
        if (bf < -1)
        {
            // RL case
            if (getBalanceFactor(r->right) > 0)
            {
                r->right = rotateRight(r->right);
            }

            // RR case or final RL rotation
            return rotateLeft(r);
        }

        // LEFT HEAVY
        if (bf > 1)
        {
            // LR case
            if (getBalanceFactor(r->left) < 0)
            {
                r->left = rotateLeft(r->left);
            }

            // LL case or final LR rotation
            return rotateRight(r);
        }

        return r;
    }


    // -----------------------------------
    // RECURSIVE INSERTION
    // -----------------------------------

    Node* add(Node* r, int v)
    {
        // Base case
        if (r == NULL)
            return new Node(v);

        // Smaller -> left
        if (v < r->data)
        {
            r->left = add(r->left, v);
        }

        // Greater -> right
        else if (v > r->data)
        {
            r->right = add(r->right, v);
        }

        // Ignore duplicates
        else
        {
            return r;
        }

        // Balance while returning
        return balance(r);
    }


    // -----------------------------------
    // RECURSIVE SEARCH
    // -----------------------------------

    Node* search(Node* r, int key)
    {
        if (r == NULL || r->data == key)
            return r;

        if (key < r->data)
            return search(r->left, key);

        return search(r->right, key);
    }


    // -----------------------------------
    // FIND MINIMUM NODE
    // -----------------------------------

    Node* minNode(Node* r)
    {
        while (r != NULL && r->left != NULL)
        {
            r = r->left;
        }

        return r;
    }


    // -----------------------------------
    // RECURSIVE DELETION
    // -----------------------------------

    // Return the new subtree root so the caller can reconnect it after deletion or rotation.
    Node* remove(Node* r, int k)
    {
        if (r == NULL)
            return NULL;

        // Search left subtree
        if (k < r->data)
        {
            r->left = remove(r->left, k);
        }

        // Search right subtree
        else if (k > r->data)
        {
            r->right = remove(r->right, k);
        }

        // Node found
        else
        {
            // CASE 1 & 2:
            // Leaf or node with one child

            if (r->left == NULL || r->right == NULL)
            {
                Node* temp = (r->left != NULL)
                    ? r->left : r->right;

                delete r;
                return temp;
            }

            // CASE 3:
            // Node with two children

            // The smallest key in the right subtree preserves the binary search tree ordering.
            Node* succ = minNode(r->right);

            // Replace with inorder successor
            r->data = succ->data;

            // Delete successor from right subtree
            r->right = remove(r->right, succ->data);
        }

        // Rebalance affected ancestors
        return balance(r);
    }


    // -----------------------------------
    // INORDER: LEFT ROOT RIGHT
    // -----------------------------------

    void inOrder(Node* r)
    {
        if (r == NULL)
            return;

        inOrder(r->left);
        cout << r->data << " ";
        inOrder(r->right);
    }


    // -----------------------------------
    // PREORDER: ROOT LEFT RIGHT
    // -----------------------------------

    void preOrder(Node* r)
    {
        if (r == NULL)
            return;

        cout << r->data << " ";
        preOrder(r->left);
        preOrder(r->right);
    }


    // -----------------------------------
    // POSTORDER: LEFT RIGHT ROOT
    // -----------------------------------

    void postOrder(Node* r)
    {
        if (r == NULL)
            return;

        postOrder(r->left);
        postOrder(r->right);
        cout << r->data << " ";
    }


    // -----------------------------------
    // FREE ALL NODES
    // -----------------------------------

    void removeNode(Node* r)
    {
        if (r == NULL)
            return;

        removeNode(r->left);
        removeNode(r->right);

        delete r;
    }


public:

    // Constructor
    AVL()
    {
        root = NULL;
    }

    // Public insertion
    void add(int data)
    {
        root = add(root, data);
    }

    // Public searching
    Node* search(int key)
    {
        return search(root, key);
    }

    // Public deletion
    void remove(int key)
    {
        root = remove(root, key);
    }

    // Public traversals
    void printInOrder()
    {
        inOrder(root);
        cout << endl;
    }

    void printPreOrder()
    {
        preOrder(root);
        cout << endl;
    }

    void printPostOrder()
    {
        postOrder(root);
        cout << endl;
    }

    // Clear tree
    void clear()
    {
        removeNode(root);
        root = NULL;
    }

    // Destructor
    ~AVL()
    {
        clear();
    }

    // Prevent shallow copying
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;
};


// =======================================
// 3. MAIN FUNCTION
// =======================================

int main()
{
    AVL tree;

    // Insertion
    tree.add(50);
    tree.add(40);
    tree.add(30);
    tree.add(60);
    tree.add(70);
    tree.add(55);

    cout << "Inorder: ";
    tree.printInOrder();

    cout << "Preorder: ";
    tree.printPreOrder();

    cout << "Postorder: ";
    tree.printPostOrder();

    // Searching
    Node* result = tree.search(55);

    if (result != NULL)
    {
        cout << "55 Found!" << endl;
    }
    else
    {
        cout << "55 Not Found!" << endl;
    }

    // Deletion
    tree.remove(40);

    cout << "After Deleting 40: ";
    tree.printInOrder();

    return 0;
}

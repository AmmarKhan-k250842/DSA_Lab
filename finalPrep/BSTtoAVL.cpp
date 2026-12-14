#include <iostream>
using namespace std;


class Node
{
    public:
    Node *left;
    Node *right;
    int height;
    int data;

    Node(int d)
    {
        right = NULL;
        left = NULL;
        height = 1;
        data = d;
    }
};


class AVL
{
    private:
    Node *root;


    int getHeight(Node *curr)
    {
        if(curr == NULL)
        {
            return -1;
        }

        return curr->height;
    }

    int getBalance(Node *curr)
    {
        if(curr == NULL)
        {
            return -1;
        }

        return getHeight(curr->left) - getHeight(curr->right);
    }

    int maximum(int a, int b)
    {
        return (a > b) ? a : b;
    }

    Node *rightRotate(Node *y)
    {
        if(y == NULL)
        {
            return y;
        }

        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + maximum(getHeight(y->left), getHeight(y->right));
        x->height = 1 + maximum(getHeight(x->left), getHeight(x->right));

        return x;
    }

    Node *leftRotate(Node *y)
    {
        if(y == NULL)
        {
            return y;
        }

        Node *x = y->right;
        Node *T2 = x->left;

        x->left = y;
        y->right = T2;

        y->height = 1 + maximum(getHeight(y->left), getHeight(y->right));
        x->height = 1 + maximum(getHeight(x->left), getHeight(x->right));

        return x;
    }



    Node *insert(Node *curr, int val)
    {
        if(curr == NULL)
        {
            return new Node(val);
        }

        if(val < curr->data)
        {
            curr->left = insert(curr->left, val);
        }
        if(val > curr->data)
        {
            curr->right = insert(curr->right, val);
        }
        else
        {
            return curr;
        }

        curr->height = 1 + maximum(getHeight(curr->left), getHeight(curr->right));
        int balance = getBalance(curr);

        if(balance > 1 && val < curr->left->data)
        {
            return rightRotate(curr);
        }
        if(balance > 1 && val > curr->left->data)
        {
            curr->left = leftRotate(curr->left);
            return rightRotate(curr);
        }
        if(balance < -1 && val > curr->right->data)
        {
            return leftRotate(curr);
        }
        if(balance < -1 && val < curr->right->data)
        {
            curr->right = rightRotate(curr->right);
            leftRotate(curr);
        }

        return curr;
    }

    Node *findMin(Node *curr)
    {
        while(curr->left != NULL)
        {
            curr = curr->left;
        }

        return curr;
    }

    Node *remove(Node *curr, int key)
    {
        if(curr == NULL)
        {
            return NULL;
        }

        if(key < curr->data)
        {
            curr->left = remove(curr->left, key);
        }
        else if(key > curr->data)
        {
            curr->right = remove(curr->right, key);
        }
        else if(key == curr->data)
        {
            if(curr->left == NULL || curr->right == NULL)
            {
                Node *temp;

                if(curr->left == NULL)
                {
                    temp = curr->right;    
                }
                else
                {
                    temp = curr->left;
                }

                delete curr;
                return temp;
            }

            Node *s = findMin(curr->right);
            curr->data = s->data;
            curr->right = remove(curr->right, s->data);
        }

        curr->height = 1 + maximum(getHeight(curr->left), getHeight(curr->right));
        int balance = getBalance(curr);

        if(balance > 1 && getBalance(curr->left) >= 0)
        {
            return rightRotate(curr);
        }
        if(balance > 1 && getBalance(curr->left) < 0)
        {
            curr->left = leftRotate(curr->left);
            return rightRotate(curr);
        }
        if(balance < -1 && getBalance(curr->right) <= 0)
        {
            return leftRotate(curr);
        }
        if(balance < -1 && getBalance(curr->right) > 0)
        {
            curr->right = rightRotate(curr->right);
            return leftRotate(curr);
        }

        return curr;
    }

    bool search(Node *curr, int key)
    {
        if(curr == NULL)
        {
            return false;
        }

        if(key < curr->data)
        {
            return search(curr->left, key);
        }
        if(key > curr->data)
        {
            return search(curr->right, key);
        }
        if(key == curr->data)
        {
            return true;
        }
    }


    Node *copyToAVL(Node *oldCurr, Node *newRoot)
    {
        if(oldCurr == NULL)
        {
            return NULL;
        }

        newRoot = insert(oldCurr, newRoot->data);
        newRoot = copyToAVL(oldCurr->left, newRoot);
        newRoot = copyToAVL(oldCurr->right, newRoot);

        return newRoot;
    }

    Node *BalanceBST(Node *curr)
    {
        Node *newRoot = copyToAVL(curr, NULL);
        return newRoot;
    }


    public:
    AVL()
    {
        root = NULL;
    }

    void insertNode(int key)
    {
        root = insert(root, key);
    }

    void removeNode(int key)
    {
        root = remove(root, key);
    }

    bool searchNode(int key)
    {
        return search(root, key);
    }

    void BalancedBST(int key)
    {
        root = BalanceBST(root);
    }

};
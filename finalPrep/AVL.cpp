#include <iostream>
using namespace std;


class Node
{
    public:
    Node *right;
    Node *left;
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
        if(curr != NULL)
        {
            return curr->height;
        }
    }
    int maximum(int a, int b)
    {
        return (a > b) ? a : b;
    }
    int getBalance(Node *curr)
    {
        if(curr != NULL)
        {
            return getHeight(curr->left) - getHeight(curr->right);
        }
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

    Node *LeftRotate(Node *y)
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

        if(val <= curr->data)
        {
            curr->left = insert(curr->left, val);
        }
        else if(val >= curr->data)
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
        if(balance < -1 && val > curr->right->data)
        {
            return LeftRotate(curr);
        }
        if(balance > 1 && val > curr->left->data)
        {
            curr->left = LeftRotate(curr->left);
            return rightRotate(curr);
        }
        if(balance < -1 && val < curr->right->data)
        {
            curr->right = rightRotate(curr->right);
            return LeftRotate(curr);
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
        else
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
        if(balance < -1 && getBalance(curr->right) <= 0)
        {
            return LeftRotate(curr);
        }
        if(balance > 1 && getBalance(curr->left) < 0)
        {
            curr->left = LeftRotate(curr->left);
            return rightRotate(curr);
        }
        if(balance < -1 && getBalance(curr->right) > 0)
        {
            curr->right = rightRotate(curr->right);
            return LeftRotate(curr);
        }

        return curr;
    }

};
#include <iostream>
using namespace std;


class Node
{
    public:
    Node *right;
    Node *left;
    int data;

    Node(int d)
    {
        right = NULL;
        left = NULL;
        data = d;
    }
}; 

class binaryTree
{
    private:
    Node *root;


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

        if(key > curr->data)
        {
            curr->right = remove(curr->right, key);
        }
        if(key < curr->data)
        {
            curr->left = remove(curr->left, key);
        }
        if(key == curr->data)
        {
            if(curr->left == NULL || curr->right == NULL)
            {
                if(curr->left == NULL)
                {
                    Node *temp = curr->right;
                    delete curr;
                    return temp;
                }
                if(curr->right == NULL)
                {
                    Node *temp = curr->left;
                    delete curr;
                    return temp;
                }
            }

            Node *s = findMin(curr->right);
            curr->data = s->data;
            curr->right = remove(curr->right, s->data);
        }

        return curr;
    }

    bool Search(Node *curr, int key)
    {
        if(curr == NULL)
        {
            return false;
        }
        if(key < curr->data)
        {
            return Search(curr->left, key);
        }
        if(key > curr->data)
        {
            return Search(curr->right, key);
        }
        if(key == curr->data)
        {
            return true;
        }
    }

    void inOrder(Node *curr)
    {
        if(curr == NULL)
        {
            return;
        }

        inOrder(curr->left);
        cout << curr->data << " ";
        inOrder(curr->right);
    }

    void preOrder(Node *curr)
    {
        if(curr == NULL)
        {
            return;
        }

        cout << curr->data << " ";
        preOrder(curr->left);
        preOrder(curr->right);
    }

    void postOrder(Node *curr)
    {
        if(curr == NULL)
        {
            return;
        }

        postOrder(curr->left);
        postOrder(curr->right);
        cout << curr->data << " ";
    }


    public:
    binaryTree()
    {
        root = NULL;
    }

    void insertNewNode(int val)
    {
        root = insert(root, val);
    }

    void removeNode(int val)
    {
        root = remove(root, val);
    }

    bool searchNode(int val)
    {
        return Search(root, val);
    }

};
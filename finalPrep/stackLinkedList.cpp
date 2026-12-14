#include <iostream>
using namespace std;


class Node
{
    public:
    int data;
    Node *next;

    Node(int d)
    {
        data = d;
        next = NULL;
    }
};


class Stack
{
    private:
    Node *top;

    public:
    Stack()
    {
        top = NULL;
    }

    bool isEmpty()
    {
        if(top == NULL)
        {
            return true;
        }

        return false;
    }

    void push(int val)
    {
        Node *newNode = new Node(val);

        newNode->next = top;
        top = newNode;
    }

    void pop()
    {
        if(isEmpty())
        {
            cout << "Empty" << endl;
            return;
        }

        Node *temp = top;
        top = top->next;

        delete temp;
    }
};
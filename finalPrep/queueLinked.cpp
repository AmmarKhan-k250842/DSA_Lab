#include <iostream>
using namespace std;


class Node
{
    public:
    Node *next;
    int data;

    Node(int d)
    {
        data = d;
        next = NULL;
    }
};  


class Queue
{
    private:
    Node *front;
    Node *rear;

    public:
    Queue()
    {
        front = NULL;
        rear = NULL;
    }


    bool isEmpty()
    {
        if(front == NULL)
        {
            return true;
        }

        return false;
    }

    void enqueue(int val)
    {
        Node *newNode = new Node(val);

        if(isEmpty())
        {
            front = newNode;
            rear = newNode;
            return;
        }

        rear->next = newNode;
        rear = newNode;
    }

    void dequeue()
    {
        if(isEmpty())
        {
            cout << "Empty" << endl;
            return;
        }

        if(front == rear)
        {
            front = rear = NULL;
            return;
        }

        Node *temp = front;
        front = front->next;

        delete temp;
    }
};
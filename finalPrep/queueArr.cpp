#include <iostream>
using namespace std;


# define MAX 5


class Queue
{
    private:
    int arr[MAX];
    int front;
    int rear;


    public:
    Queue()
    {
        front = -1;
        rear = -1;
    }

    bool isEmpty()
    {
        if(front == -1)
        {
            return true;
        }

        return false;
    }

    bool isFull()
    {
        if(rear == MAX - 1)
        {
            return true;
        }

        return false;
    }

    void enqueue(int val)
    {
        if(isFull())
        {
            cout << "Full" << endl;
            return;
        }

        if(front == -1)
        {
            front++;
        }

        arr[++rear] = val;
    }

    int dequeue()
    {
        if(isEmpty())
        {
            cout << "Empty" << endl;
            return -1;
        }
        
        int x = arr[front++];

        if(front == rear)
        {
            front = rear = -1;
        }

        return x;
    }
};
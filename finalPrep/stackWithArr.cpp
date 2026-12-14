#include <iostream>
using namespace std;


# define MAX 5


class stack
{
    private:
    int arr[MAX];
    int front;


    public:
    stack()
    {
        front = -1;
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
        if(front >= MAX - 1)
        {
            return true;
        }

        return false;
    }

    void push(int val)
    {
        if(isFull())
        {
            cout << "Stack full" << endl;
            return;
        }

        arr[++front] = val;
    }

    int pop()
    {
        if(isEmpty())
        {
            cout << "Stack is Empty" << endl;
            return;
        }

        int x = arr[front--];
        return x;
    }
};
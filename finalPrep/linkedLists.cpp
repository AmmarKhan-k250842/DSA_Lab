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


class linkedList
{
    private:
    Node *head;
    Node *tail;


    public:
    linkedList()
    {
        head = NULL;
        tail = NULL;
    }


    void insertAtFront(int val)
    {
        Node *newNode = new Node(val);

        if(head == NULL)
        {
            head = newNode;
            tail = newNode;
            return;
        }

        newNode->next = head;
        head = newNode;
    }

    void insertAtBack(int val)
    {
        Node *newNode = new Node(val);

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
            return;
        }

        tail->next = newNode;
        tail = newNode;
    }

    void insertAtPos(int val, int pos)
    {
        Node *newNode = new Node(val);
        
        if(head == NULL)
        {
            head = newNode;
            tail = newNode;
            return;
        }

        Node *temp = head;

        for(int i = 0; i < pos - 1; i++)
        {
            if(temp == NULL)
            {
                cout << "Invalid Index" << endl;
                return;
            }

            temp = temp->next;
        }

        if(temp == NULL)
        {
            cout << "Invalid Index" << endl;
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteFromFront()
    {
        if(head == NULL)
        {
            cout << "Empty" << endl;
            return;
        }

        Node *temp = head;
        head = head->next;
        delete temp;
    }

    void deleteFromBack()
    {
        if(head == NULL)
        {
            cout << "Empty" << endl;
            return;
        }

        Node *temp = head;

        while(temp->next != tail)
        {
            temp = temp->next;
        }

        delete tail;
        tail = temp;
        temp->next = NULL;
    }

    void deleteFromPos(int pos)
    {
        if(head == NULL)
        {
            cout << "Empty" << endl;
            return;
        }

        Node *temp = head;

        for(int i = 0; i < pos - 1; i++)
        {
            if(temp == NULL)
            {
                cout << "Invalid Index" << endl;
                return;
            }

            temp = temp->next;
        }

        if(temp == NULL)
        {
            cout << "Invalid Index" << endl;
            return;
        }

        Node *toDelete = temp->next;

        if(toDelete == tail)
        {
            delete toDelete;
            tail = temp;
            temp->next = NULL;
        }
        else
        {
            temp->next = toDelete->next;
            delete toDelete;
        }
    }

};
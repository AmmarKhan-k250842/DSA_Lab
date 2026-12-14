#include <iostream>
using namespace std;


class Node
{
    public:
    Node *next;
    Node *prev;
    int data;

    Node(int d)
    {
        data = d;
        next = NULL;
        prev = NULL;
    }
};


class doublyCircular
{
    private:
    Node *head;
    Node *tail;

    public:
    doublyCircular()
    {
        head = NULL;
        tail = NULL;
    }


    void insertAtStart(int val)
    {
        Node *newNode = new Node(val);

        if(head == NULL)
        {
            head = newNode;
            tail = newNode;
            head->next = tail;
            head->prev = tail;
            tail->prev = head;
            tail->next = head;
        }

        newNode->next = head;
        head = newNode;
        tail->next = head;
        newNode->prev = tail;
    }

    void insertAtBack(int val)
    {
        Node *newNode = new Node(val);

        if(head == NULL)
        {
            head = newNode;
            tail = newNode;
            head->next = tail;
            head->prev = tail;
            tail->prev = head;
            tail->next = head;
        }
        
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
        tail->next = head;
    }
};
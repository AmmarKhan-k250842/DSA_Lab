#include <iostream>
using namespace std;


class Node
{
    public:
    Node *next;
    int key;

    Node(int k)
    {
        key = k;
        next = NULL;
    }
};


class chainHashTable
{
    private:
    Node **table;
    int size;

    int intHash(int key)
    {
        return key % size;
    }

    public:
    chainHashTable(int s) : size(s)
    {
        table = new Node*[size];
        for(int i = 0; i < size; i++)
        {
            table[i] = NULL;
        }
    }

    void insert(int key)
    {
        int index = intHash(key);
        Node *curr = new Node(key);

        curr->next = table[index];
        table[index] = curr;
    }

    void remove(int key)
    {
        int index = intHash(key);
        Node *curr = table[index];
        Node *prev =  NULL;

        while(curr != NULL && curr->key != key)
        {
            prev = curr;
            curr = curr->next;
        }

        if(curr == NULL)
        {
            return;
        }
        if(prev != NULL)
        {
            prev->next = curr->next;
        }
        else
        {
            table[index] = curr->next;
        }

        delete curr;
    }

    bool search(int key)
    {
        int index = intHash(key);
        Node *curr = table[index];

        while(curr != NULL && curr->key != key)
        {
            curr = curr->next;
        }

        if(curr == NULL)
        {
            return false;
        }
        else if(curr->key == key)
        {
            return true;
        }

        return false;
    }


};



// string Hash

int stringHash(int size, const char *s)
{
    int h = 0;
    for(int i = 0; s[i] != '\0'; i++)
    {
        h = (h * 256 + s[i]) % size;
    }

    return h;
}

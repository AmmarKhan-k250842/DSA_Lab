#include <iostream>
using namespace std;


enum State {EMPTY, OCCUPIED, DELETED};

class hashTable
{
    private:
    int *keys;
    State *state;
    int size;

    int hash1(int key)
    {
        return key % size;
    }

    int hash2(int key)
    {
        return 7 - (key % 7);
    }

    int probe(int key, int j)
    {
        return (hash1(key) + (j * hash2(key))) % size;
    }

    void init()
    {
        keys = new int[size];
        state = new State[size];

        for(int i = 0; i < size; i++)
        {
            state[i] = EMPTY;
            keys[i] = 0;
        }
    }


    public:
    hashTable(int s) : size(s)
    {
        init();
    }

    bool insert(int key)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i);

            if(state[index] != OCCUPIED)
            {
                keys[index] = key;
                state[index] = OCCUPIED;
                return true;
            }
        }

        return false;
    }

    int search(int key)
    {
        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i);
            
            if(state[index] == EMPTY) return -1;
            if(state[index] == OCCUPIED && keys[index] == key) return index;
        }

        return -1;
    }

    bool remove(int key)
    {
        if(search(key) == -1)
        {
            return false;
        }
        else
        {
            int index = search(key);
            state[index] = DELETED;
            return true;
        }

        return false;
    }

};
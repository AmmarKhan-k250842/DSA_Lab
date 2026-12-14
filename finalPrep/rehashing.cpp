#include <iostream>
using namespace std;


enum State {EMPTY, OCCUPIED, DELETED};

class hashTable
{
    private:
    int *keys;
    State *state;
    int count;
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

    bool isPrime(int n)
    {
        if(n < 2) return false;
        for(int i = 2; i * i <= n; i++)
        {
            if(n % i == 0) return false;
        }
        return true;
    }
    int nextPrime(int n)
    {
        while(!isPrime(n)) n++;
        return n;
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

        count = 0;
    }


    public:
    hashTable(int s) : size(s)
    {
        init();
    }

    double loadFactor()
    {
        return (double)count / size;
    }

    void rehash()
    {
        int *oldKeys = keys;
        State *oldState = state;
        int oldSize = size;

        size = nextPrime( 2 * oldSize );
        init();
        for(int i = 0; i < oldSize; i++)
        {
            if(oldState[i] == OCCUPIED)
            {
                insert(oldKeys[i]);
            }
        }

        delete[] oldKeys;
        delete[] oldState;
    }

    bool insert(int key)
    {
        if(loadFactor() >= 0.7)
        {
            rehash();
        }

        for(int i = 0; i < size; i++)
        {
            int index = probe(key, i);
            if(state[i] != OCCUPIED)
            {
                state[i] = OCCUPIED;
                keys[i] = key;
                count++;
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
        int index = search(key);

        if(index == -1)
        {
            return false;
        }

        state[index] = OCCUPIED;
        keys[index] = key;
        count--;
        return true;
    }
};
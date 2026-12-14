#include <iostream>
using namespace std;


class Node
{
    public:
    int data;

    Node()
    {
        data = 0;
    }
};


class binaryheap
{
    private:
    static const int MAX = 50;
    int size;
    int heapType;
    Node heap[MAX];

    bool higherPriority(int a, int b)
    {
        if(heapType == 1)
        {
            return a > b;
        }
        else
        {
            return a < b;
        }
    }

    void swapIndex(int a, int b)
    {
        int temp = heap[a].data;
        heap[a].data = heap[b].data;
        heap[b].data = temp;
    }

    void heapifyUp(int index)
    {
        while(index > 0)
        {
            int parent = (index - 1) / 2;

            if(higherPriority(heap[index].data, heap[parent].data))
            {
                swapIndex(index, parent);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        while(true)
        {
            int largest = index;
            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;

            if(leftChild < size && higherPriority(heap[leftChild].data, heap[largest].data))
            {
                largest = leftChild;
            }
            if(rightChild < size && higherPriority(heap[rightChild].data, heap[largest].data))
            {
                largest = rightChild;
            }
            if(largest == index)
            {
                break;
            }

            swapIndex(index, largest);
            index = largest;
        }
    }


    public:
    binaryheap(int t) 
    {
        size = 0;
        heapType = t;
    }

    void insert(int val)
    {
        if(size >= MAX)
        {
            return;
        }

        heap[size].data = val;
        size++;
        heapifyUp(size - 1);
    }

    void remove()
    {
        if(size == 0)
        {
            return;
        }

        heap[0].data = heap[size - 1].data;
        size--;
        
        if(size > 0)
        {
            heapifyDown(0);
        }
    }

    void buildHeap(int arr[], int n)
    {
        if(n > MAX)
        {
            return;
        }

        for(int i = 0; i < n; i++)
        {
            heap[i].data = arr[i];
        }

        size = n;

        for(int j = (size/2) - 1; j >= 0; j--)
        {
            heapifyDown(j);
        }
    }

    void buildByInsertion(int arr[], int n)
    {
        if(n > MAX)
        {
            return;
        }

        size = 0;

        for(int i = 0; i < n; i++)
        {
            insert(arr[i]);
        }
    }
};
#include <iostream>
using namespace std;


class binaryHeap
{
    private:
    static const int MAX = 20;
    int heap[MAX];
    int size;

    void heapifyUp(int index)
    {
        while(index > 0)
        {
            int parent = (index - 1) / 2;

            if(heap[index] > heap[parent])
            {
                int temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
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

            if(leftChild < size && heap[leftChild] > heap[largest])
            {
                largest = leftChild;
            }
            if(rightChild < size && heap[rightChild] > heap[largest])
            {
                largest = rightChild;
            }
            if(largest == index)
            {
                break;
            }

            int temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;
            index = largest;
        }
    }


    public:
    binaryHeap() : size(0) {}


    void insert(int val)
    {
        if(size >= MAX)
        {
            return;
        }

        heap[size] = val;
        size++;
        heapifyUp(size - 1);
    }

    void remove()
    {
        if(size < 0)
        {
            return;
        }

        heap[0] = heap[size - 1];
        size--;

        if(size > 0)
        {
            heapifyDown(0);
        }
    }
};
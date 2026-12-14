#include <iostream>
using namespace std;


int partition(int arr[], int st, int end)
{
    int index = st - 1;
    int pivot = arr[end];

    for(int i = st; i < end; i++)
    {
        if(arr[i] <= pivot)
        {
            index++;
            int temp = arr[i];
            arr[i] = arr[index];
            arr[index] = temp;
        }
    }

    index++;
    int temp2 = arr[index];
    arr[index] = arr[end];
    arr[end] = temp2;

    return index;
}


void quickSort(int arr[], int st, int end)
{
    if(st < end)
    {
        int pivotIndex = partition(arr, st, end);

        quickSort(arr, st, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, end);
    }
}

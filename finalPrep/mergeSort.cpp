#include <iostream>
using namespace std;

# define MAX 5


void merge(int arr[], int st, int mid, int end)
{
    int i = st;
    int j = mid + 1;
    int index = 0;
    int temp[MAX];

    while(i <= mid && j <= end)
    {
        if(arr[i] <= arr[j])
        {
            temp[index] = arr[i];
            index++;
        }
        if(arr[j] <= arr[i])
        {
            temp[index] = arr[j];
            index++;
        }
    }

    while(i <= mid)
    {
        temp[index] = arr[i];
        index++;
    }
    while(j <= end)
    {
        temp[index] = arr[j];
        index++;
    }

    for(int k = 0; k < index; k++)
    {
        arr[st + k] = temp[k];
    }
}

void mergeSort(int arr[], int st, int end)
{
    if(st < end)
    {
        int mid = st + ((end - st) / 2);

        mergeSort(arr, st, mid);
        mergeSort(arr, mid + 1, end);

        merge(arr, st, mid, end);
    }
}
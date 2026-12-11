
#include "PriorityQueue.h"
#include "PriorityEngine.h"
#include <iostream>
#include <algorithm>
using namespace std;

PriorityQueue::PriorityQueue()
{
    capacity = 1000;
    size = 0;

    arr = new Patient *[capacity + 1];
}

void PriorityQueue::resize()
{
    int newCapacity = capacity + 500;

    Patient **newArr = new Patient *[newCapacity + 1];

    for (int i = 1; i <= size; i++)
    {
        newArr[i] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    capacity = newCapacity;
}

bool PriorityQueue::insert(Patient *patient)
{
    if (patient == nullptr)
        return false;

    if (size == capacity)
    {
        resize();
    }

    arr[++size] = patient;

    heapifyUp(size);

    return true;
}

void PriorityQueue::heapifyUp(int index)
{
    while (index > 1)
    {
        int parent = index / 2;

        if (arr[index]->priorityScore > arr[parent]->priorityScore)
        {
            swap(arr[index], arr[parent]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

Patient *PriorityQueue::removeMax()
{
    if (size == 0)
        return nullptr;

    Patient *highest = arr[1];

    arr[1] = arr[size];
    size--;

    if (size > 0)
    {
        heapifyDown(1);
    }

    return highest;
}

void PriorityQueue::heapifyDown(int index)
{
    while (index <= size)
    {
        int leftChild = 2 * index;
        int rightChild = 2 * index + 1;
        int largest = index;

        if (leftChild <= size &&
            arr[leftChild]->priorityScore > arr[largest]->priorityScore)
        {
            largest = leftChild;
        }

        if (rightChild <= size &&
            arr[rightChild]->priorityScore > arr[largest]->priorityScore)
        {
            largest = rightChild;
        }

        if (largest != index)
        {
            swap(arr[index], arr[largest]);
            index = largest;
        }
        else
        {
            break;
        }
    }
}

void PriorityQueue::display()
{
    if (size == 0)
    {
        cout << "Priority Queue is empty." << endl;
        return;
    }

    for (int i = 1; i <= size; i++)
    {
        cout << "Patient: " << arr[i]->name
             << " | Priority: " << arr[i]->priorityScore << endl;
    }
}

void PriorityQueue::rebuild(int currentTime)
{
    for (int i = 1; i <= size; i++)
    {
        calculatePriority(arr[i], currentTime);
    }

    for (int i = size / 2; i >= 1; i--)
    {
        heapifyDown(i);
    }
}
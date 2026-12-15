#include "PriorityQueue.h"
#include "PriorityEngine.h"
#include <algorithm>

PriorityQueue::PriorityQueue()
{
    capacity = 100;
    size = 0;

    arr = new Patient *[capacity + 1];
}

PriorityQueue::~PriorityQueue()
{
    delete[] arr;
}

void PriorityQueue::resize()
{
    int newCapacity = capacity * 2;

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

    if (patient->status != "Waiting")
        return false;

    if (size == capacity)
        resize();

    size++;

    arr[size] = patient;

    heapifyUp(size);

    return true;
}

Patient *PriorityQueue::removeMax()
{
    if (size == 0)
        return nullptr;

    Patient *highest = arr[1];

    arr[1] = arr[size];
    arr[size] = nullptr;

    size--;

    if (size > 0)
        heapifyDown(1);

    return highest;
}

Patient *PriorityQueue::peek()
{
    if (size == 0)
        return nullptr;

    return arr[1];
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

void PriorityQueue::heapifyUp(int index)
{
    while (index > 1)
    {
        int parent = index / 2;

        if (higherPriority(arr[index], arr[parent]))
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

void PriorityQueue::heapifyDown(int index)
{
    while (index <= size)
    {
        int leftChild = 2 * index;
        int rightChild = 2 * index + 1;

        int highest = index;

        if (leftChild <= size &&
            higherPriority(arr[leftChild], arr[highest]))
        {
            highest = leftChild;
        }

        if (rightChild <= size &&
            higherPriority(arr[rightChild], arr[highest]))
        {
            highest = rightChild;
        }

        if (highest != index)
        {
            swap(arr[index], arr[highest]);

            index = highest;
        }
        else
        {
            break;
        }
    }
}

bool PriorityQueue::higherPriority(Patient *p1, Patient *p2)
{
    if (p1->priorityScore != p2->priorityScore)
        return p1->priorityScore > p2->priorityScore;

    if (p1->arrivalTime != p2->arrivalTime)
        return p1->arrivalTime < p2->arrivalTime;

    return p1->id < p2->id;
}

bool PriorityQueue::isEmpty()
{
    return size == 0;
}

void PriorityQueue::clear()
{
    for (int i = 1; i <= size; i++)
    {
        arr[i] = nullptr;
    }

    size = 0;
}

void PriorityQueue::display()
{
    if (isEmpty())
    {
        cout << "Priority Queue is empty." << endl;
        return;
    }

    for (int i = 1; i <= size; i++)
    {
        cout << "Patient ID: " << arr[i]->id
             << " | Name: " << arr[i]->name
             << " | Severity: " << arr[i]->severity
             << " | Waiting: " << arr[i]->waitingTime
             << " | Priority: " << arr[i]->priorityScore
             << endl;
    }
}
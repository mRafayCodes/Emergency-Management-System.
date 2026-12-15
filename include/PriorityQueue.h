#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "Models.h"

struct PriorityQueue
{
    Patient **arr;
    int size;
    int capacity;

    PriorityQueue();
    ~PriorityQueue();

    PriorityQueue(const PriorityQueue &) = delete;
    PriorityQueue &operator=(const PriorityQueue &) = delete;

    void resize();
    void rebuild(int currentTime);

    bool insert(Patient *patient);
    Patient *removeMax();
    Patient *peek();

    void heapifyUp(int index);
    void heapifyDown(int index);

    bool higherPriority(Patient *p1, Patient *p2);

    bool isEmpty();
    void clear();
    void display();
};

#endif
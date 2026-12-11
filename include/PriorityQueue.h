
#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "Models.h"

struct PriorityQueue
{
    Patient **arr;
    int size;
    int capacity;

    PriorityQueue();

    void resize();
    void rebuild(int currentTime);

    bool insert(Patient *patient);
    Patient *removeMax();

    void heapifyUp(int index);
    void heapifyDown(int index);

    void display();
};

#endif

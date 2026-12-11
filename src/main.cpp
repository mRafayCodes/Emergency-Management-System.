#include "PriorityQueue.h"
#include "PriorityEngine.h"
#include <iostream>
using namespace std;

int main()
{
    PriorityQueue pq;

    Patient *p1 = new Patient(1, "Ali", 0, 3, "Cardiology");
    Patient *p2 = new Patient(2, "Ahmed", 1, 1, "Neurology");
    Patient *p3 = new Patient(3, "Sara", 2, 2, "Cardiology");

    calculatePriority(p1, 5);
    calculatePriority(p2, 5);
    calculatePriority(p3, 5);

    pq.insert(p1);
    pq.insert(p2);
    pq.insert(p3);

    pq.display();
    cout << "\nBefore Rebuild:\n";
    pq.display();

    pq.rebuild(10);

    cout << "\nAfter Rebuild:\n";
    pq.display();

    return 0;
}
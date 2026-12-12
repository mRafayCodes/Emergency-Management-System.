#include <iostream>
#include "SimulationEngine.h"
#include "ResourceAllocator.h"

using namespace std;

int main()
{
    addDoctor(1, "Dr. Ali", {"General", "Emergency"});
    addDoctor(2, "Dr. Ahmed", {"Cardiology"});
    addDoctor(3, "Dr. Hassan", {"Surgery"});
    addDoctor(4, "Dr. Usman", {"Neurology"});
    addDoctor(5, "Dr. Bilal", {"Emergency"});

    initializeRooms(8);

    runSimulation("data/patients_10.csv");

    return 0;
}
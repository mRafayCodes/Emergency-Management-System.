#ifndef SIMULATION_ENGINE_H
#define SIMULATION_ENGINE_H

#include "Models.h"
#include "DataLoader.h"

extern int currentTime;

void processArrivals(int id, string name,
                     int severity, string requirement,
                     int duration);

void updatePriorities();
void assignWaitingPatients();
void processCompletions();

void runSimulation(string filename);
void displayHospitalStatus();

#endif
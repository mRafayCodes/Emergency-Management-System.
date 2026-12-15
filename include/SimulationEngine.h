#ifndef SIMULATION_ENGINE_H
#define SIMULATION_ENGINE_H

#include "Models.h"
#include "DataLoader.h"
#include "PriorityQueue.h"

extern int currentTime;
extern PriorityQueue waitingPatients;

void processArrivals(int id, string name,
                     int severity, string requirement,
                     int duration);

void processEvents(vector<Event> &events, int &eventIndex);

void updatePriorities();
void assignWaitingPatients();
void processCompletions();

void runSimulation(string filename,
                   string eventFilename = "data/events_standard.csv");

void displayHospitalStatus();
void resetSimulation();

#endif
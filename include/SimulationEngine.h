#ifndef SIMULATION_ENGINE_H
#define SIMULATION_ENGINE_H

#include "Models.h"
#include "DataLoader.h"
#include "PriorityQueue.h"

extern int currentTime;
extern PriorityQueue waitingPatients;

// Display Functions

void displayHospitalStatus();
void displayInteractiveMenu();

// Patient and Event Processing

bool processArrivals(int id, string name,
                     int severity, string requirement,
                     int duration);

bool processEvents(vector<Event> &events, int &eventIndex);

// Simulation Functions

void updatePriorities();
void assignWaitingPatients();
void processCompletions();

// Live Addition

void addLivePatient();
void addLiveDoctor();

// Simulation Modes

bool runSimulation(string filename,
                   string eventFilename = "data/events_standard.csv");

void runInteractiveSimulation(string filename,
                              string eventFilename);

void resetSimulation();

#endif
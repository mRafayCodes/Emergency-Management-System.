#ifndef TREATMENT_MANAGER_H
#define TREATMENT_MANAGER_H

#include "Models.h"

// Active Treatment Linked List
extern Treatment *activeTreatments;

// Treatment Functions
bool startTreatment(Patient *patient, int currentTime);
void addActiveTreatment(Treatment *treatment);
void displayActiveTreatments();
void checkCompletedTreatments(int currentTime);
void clearTreatments();

#endif
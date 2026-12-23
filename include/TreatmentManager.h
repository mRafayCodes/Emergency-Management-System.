#ifndef TREATMENT_MANAGER_H
#define TREATMENT_MANAGER_H

#include "Models.h"

extern Treatment *activeTreatments;

bool startTreatment(Patient *patient, int currentTime);

void checkCompletedTreatments(int currentTime);

void displayActiveTreatments();

void clearTreatments();

#endif
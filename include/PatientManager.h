#ifndef PATIENT_MANAGER_H
#define PATIENT_MANAGER_H

#include "Models.h"

extern Patient *head;

bool insertPatient(int id, string name, int severity,
                   string requirement, int currentTime);

void displayPatients(int currentTime);

Patient *searchPatient(int id);

int calculateWaitingTime(Patient *patient, int currentTime);

bool updatePatientSeverity(int id, int newSeverity);

bool updatePatientRequirement(int id, string newRequirement);

bool deletePatient(int id);

void clearPatients();

#endif
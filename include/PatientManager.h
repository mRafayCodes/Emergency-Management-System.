
#ifndef PATIENT_MANAGER_H
#define PATIENT_MANAGER_H

#include "Models.h"

void insertPatient(int id, string name, int arrival,
                   int severity, string requirement);

void displayPatients();

Patient* searchPatient(int id);

void updatePatient(int id, int newSeverity);

#endif

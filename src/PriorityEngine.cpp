#include "PriorityEngine.h"
#include "PatientManager.h"
int calculatePriority(Patient* patient, int currentTime)
{
    if (patient == nullptr)
        return 0;

    int waiting = calculateWaitingTime(patient, currentTime);

    int score = (6 - patient->severity) * 100 + waiting;
     patient->priorityScore = score;

    return score;
}
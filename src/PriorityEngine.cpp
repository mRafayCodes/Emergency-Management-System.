#include "PriorityEngine.h"
#include "PatientManager.h"

static PriorityStrategy currentStrategy = DYNAMIC_AGING;

void setPriorityStrategy(PriorityStrategy strategy)
{
    currentStrategy = strategy;
}

PriorityStrategy getPriorityStrategy()
{
    return currentStrategy;
}

int calculatePriority(Patient *patient, int currentTime)
{
    if (patient == nullptr)
        return 0;

    int waiting = calculateWaitingTime(patient, currentTime);

    int baseScore = (6 - patient->severity) * 100;

    int score = baseScore;

    if (currentStrategy == DYNAMIC_AGING)
    {
        if (patient->severity == 1)
        {
            score = 500;
        }
        else
        {
            // here 2 is the aging factor.hogher the  aging factor greater is the importmnace of waiting time in priorty calculation.
            score = baseScore + waiting * 2;

            if (score >= 500)
                score = 499;
        }
    }

    patient->priorityScore = score;

    return score;
}
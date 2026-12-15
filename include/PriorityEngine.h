#ifndef PRIORITY_ENGINE_H
#define PRIORITY_ENGINE_H

#include "Models.h"

enum PriorityStrategy
{
    SEVERITY_FIRST,
    DYNAMIC_AGING
};

void setPriorityStrategy(PriorityStrategy strategy);

PriorityStrategy getPriorityStrategy();

int calculatePriority(Patient *patient, int currentTime);

#endif
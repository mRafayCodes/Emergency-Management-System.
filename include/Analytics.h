#ifndef ANALYTICS_H
#define ANALYTICS_H

struct SimulationResult
{
    int totalPatients = 0;
    int completedPatients = 0;
    int waitingPatients = 0;
    int treatingPatients = 0;

    double averageWaitingTime = 0;
    int maximumWaitingTime = 0;

    int criticalPatients = 0;
    int untreatedCriticalPatients = 0;
    double criticalResponseTime = 0;

    double doctorUtilization = 0;
    double roomUtilization = 0;

    int excessiveWaitingPatients = 0;
    int simulationTime = 0;
};

void updateResourceUsage();

SimulationResult calculateAnalytics(int currentTime);

void displayAnalytics(int currentTime);

void displayComparison(const SimulationResult &first,
                       const SimulationResult &second);

void resetAnalytics();

#endif
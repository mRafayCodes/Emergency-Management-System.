#include "Analytics.h"
#include "PatientManager.h"
#include "ResourceAllocator.h"
#include <iomanip>

using namespace std;

long long busyDoctorTime = 0;
long long busyRoomTime = 0;

long long totalDoctorTime = 0;
long long totalRoomTime = 0;

const int WAITING_THRESHOLD = 20;

// Resource Usage

void updateDoctorUsage(Doctor *root)
{
    if (root == nullptr)
        return;

    totalDoctorTime++;

    if (root->currentPatientId != -1)
        busyDoctorTime++;

    updateDoctorUsage(root->left);
    updateDoctorUsage(root->right);
}

void updateResourceUsage()
{
    updateDoctorUsage(doctorRoot);

    for (int i = 0; i < roomCount; i++)
    {
        totalRoomTime++;

        if (rooms[i].currentPatientId != -1)
            busyRoomTime++;
    }
}

// Calculate Analytics

SimulationResult calculateAnalytics(int currentTime)
{
    SimulationResult result;

    long long totalWaitingTime = 0;
    long long criticalWaitingTime = 0;

    int treatedCriticalPatients = 0;

    Patient *patient = head;

    while (patient != nullptr)
    {
        result.totalPatients++;

        if (patient->status == "Completed")
            result.completedPatients++;

        else if (patient->status == "Waiting")
            result.waitingPatients++;

        else if (patient->status == "In Treatment")
            result.treatingPatients++;

        int waitingTime =
            calculateWaitingTime(patient, currentTime);

        totalWaitingTime += waitingTime;

        if (waitingTime > result.maximumWaitingTime)
            result.maximumWaitingTime = waitingTime;

        if (waitingTime > WAITING_THRESHOLD)
            result.excessiveWaitingPatients++;

        if (patient->severity == 1)
        {
            result.criticalPatients++;

            if (patient->treatmentStartTime != -1)
            {
                treatedCriticalPatients++;
                criticalWaitingTime += waitingTime;
            }
            else
            {
                result.untreatedCriticalPatients++;
            }
        }

        patient = patient->next;
    }

    if (result.totalPatients > 0)
    {
        result.averageWaitingTime =
            (double)totalWaitingTime / result.totalPatients;
    }

    if (treatedCriticalPatients > 0)
    {
        result.criticalResponseTime =
            (double)criticalWaitingTime / treatedCriticalPatients;
    }

    if (totalDoctorTime > 0)
    {
        result.doctorUtilization =
            (double)busyDoctorTime / totalDoctorTime * 100;
    }

    if (totalRoomTime > 0)
    {
        result.roomUtilization =
            (double)busyRoomTime / totalRoomTime * 100;
    }

    result.simulationTime = currentTime;

    return result;
}

// Display Analytics

void displayAnalytics(int currentTime)
{
    SimulationResult result = calculateAnalytics(currentTime);

    cout << fixed << setprecision(2);

    cout << "\n========== SIMULATION ANALYTICS ==========\n";

    cout << "Total Patients           : "
         << result.totalPatients << endl;

    cout << "Completed Patients       : "
         << result.completedPatients << endl;

    cout << "Waiting Patients         : "
         << result.waitingPatients << endl;

    cout << "Patients In Treatment    : "
         << result.treatingPatients << endl;

    cout << "Average Waiting Time     : "
         << result.averageWaitingTime << endl;

    cout << "Maximum Waiting Time     : "
         << result.maximumWaitingTime << endl;

    cout << "Critical Patients        : "
         << result.criticalPatients << endl;

    cout << "Critical Response Time   : ";

    if (result.criticalPatients > result.untreatedCriticalPatients)
        cout << result.criticalResponseTime << endl;
    else
        cout << "N/A\n";

    cout << "Untreated Critical       : "
         << result.untreatedCriticalPatients << endl;

    cout << "Doctor Utilization       : "
         << result.doctorUtilization << "%\n";

    cout << "Room Utilization         : "
         << result.roomUtilization << "%\n";

    cout << "Excessive Waiting (> "
         << WAITING_THRESHOLD << ") : "
         << result.excessiveWaitingPatients << endl;

    cout << "Simulation Time          : "
         << result.simulationTime << endl;

    cout << "==========================================\n";
}

// Strategy Comparison

void displayComparison(const SimulationResult &first,
                       const SimulationResult &second)
{
    cout << fixed << setprecision(2);

    cout << "\n================ STRATEGY COMPARISON ================\n\n";

    cout << left << setw(28) << "Metric"
         << right << setw(16) << "Severity First"
         << setw(16) << "Dynamic Aging" << endl;

    cout << string(60, '-') << endl;

    cout << left << setw(28) << "Total Patients"
         << right << setw(16) << first.totalPatients
         << setw(16) << second.totalPatients << endl;

    cout << left << setw(28) << "Completed Patients"
         << right << setw(16) << first.completedPatients
         << setw(16) << second.completedPatients << endl;

    cout << left << setw(28) << "Waiting Patients"
         << right << setw(16) << first.waitingPatients
         << setw(16) << second.waitingPatients << endl;

    cout << left << setw(28) << "Patients In Treatment"
         << right << setw(16) << first.treatingPatients
         << setw(16) << second.treatingPatients << endl;

    cout << left << setw(28) << "Average Waiting Time"
         << right << setw(16) << first.averageWaitingTime
         << setw(16) << second.averageWaitingTime << endl;

    cout << left << setw(28) << "Maximum Waiting Time"
         << right << setw(16) << first.maximumWaitingTime
         << setw(16) << second.maximumWaitingTime << endl;

    cout << left << setw(28) << "Critical Patients"
         << right << setw(16) << first.criticalPatients
         << setw(16) << second.criticalPatients << endl;

    cout << left << setw(28) << "Critical Response Time"
         << right;

    if (first.criticalPatients > first.untreatedCriticalPatients)
        cout << setw(16) << first.criticalResponseTime;
    else
        cout << setw(16) << "N/A";

    if (second.criticalPatients > second.untreatedCriticalPatients)
        cout << setw(16) << second.criticalResponseTime;
    else
        cout << setw(16) << "N/A";

    cout << endl;

    cout << left << setw(28) << "Untreated Critical"
         << right << setw(16) << first.untreatedCriticalPatients
         << setw(16) << second.untreatedCriticalPatients << endl;

    cout << left << setw(28) << "Doctor Utilization (%)"
         << right << setw(16) << first.doctorUtilization
         << setw(16) << second.doctorUtilization << endl;

    cout << left << setw(28) << "Room Utilization (%)"
         << right << setw(16) << first.roomUtilization
         << setw(16) << second.roomUtilization << endl;

    cout << left << setw(28) << "Excessive Waiting"
         << right << setw(16) << first.excessiveWaitingPatients
         << setw(16) << second.excessiveWaitingPatients << endl;

    cout << left << setw(28) << "Simulation Time"
         << right << setw(16) << first.simulationTime
         << setw(16) << second.simulationTime << endl;

    cout << string(60, '-') << endl;
}

// Reset Analytics

void resetAnalytics()
{
    busyDoctorTime = 0;
    busyRoomTime = 0;

    totalDoctorTime = 0;
    totalRoomTime = 0;
}
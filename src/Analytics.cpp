#include "Analytics.h"
#include "PatientManager.h"
#include "ResourceAllocator.h"
#include <iomanip>

long long busyDoctorTime = 0;
long long busyRoomTime = 0;

long long totalDoctorTime = 0;
long long totalRoomTime = 0;

const int WAITING_THRESHOLD = 20;

// ==========================================
// RESOURCE USAGE
// ==========================================

void updateResourceUsage()
{
    Doctor *doctor = freeDoctors;

    while (doctor != nullptr)
    {
        totalDoctorTime++;
        doctor = doctor->next;
    }

    doctor = busyDoctors;

    while (doctor != nullptr)
    {
        totalDoctorTime++;

        if (doctor->currentPatientId != -1)
            busyDoctorTime++;

        doctor = doctor->next;
    }

    for (int i = 0; i < roomCount; i++)
    {
        totalRoomTime++;

        if (rooms[i].currentPatientId != -1)
            busyRoomTime++;
    }
}

// ==========================================
// ANALYTICS
// ==========================================

void displayAnalytics(int currentTime)
{
    int totalPatients = 0;
    int completedPatients = 0;
    int waitingPatients = 0;
    int treatingPatients = 0;

    int maximumWaitingTime = 0;
    long long totalWaitingTime = 0;

    int criticalPatients = 0;
    int treatedCriticalPatients = 0;
    long long criticalWaitingTime = 0;

    int excessiveWaitingPatients = 0;

    Patient *patient = head;

    while (patient != nullptr)
    {
        totalPatients++;

        if (patient->status == "Completed")
            completedPatients++;

        else if (patient->status == "Waiting")
            waitingPatients++;

        else if (patient->status == "In Treatment")
            treatingPatients++;

        int waitingTime = calculateWaitingTime(
            patient, currentTime);

        totalWaitingTime += waitingTime;

        if (waitingTime > maximumWaitingTime)
            maximumWaitingTime = waitingTime;

        if (waitingTime > WAITING_THRESHOLD)
            excessiveWaitingPatients++;

        if (patient->severity == 1)
        {
            criticalPatients++;

            if (patient->treatmentStartTime != -1)
            {
                treatedCriticalPatients++;
                criticalWaitingTime += waitingTime;
            }
        }

        patient = patient->next;
    }

    double averageWaitingTime = 0;
    double criticalResponseTime = 0;

    double doctorUtilization = 0;
    double roomUtilization = 0;

    if (totalPatients > 0)
    {
        averageWaitingTime =
            (double)totalWaitingTime / totalPatients;
    }

    if (treatedCriticalPatients > 0)
    {
        criticalResponseTime =
            (double)criticalWaitingTime /
            treatedCriticalPatients;
    }

    if (totalDoctorTime > 0)
    {
        doctorUtilization =
            (double)busyDoctorTime /
            totalDoctorTime * 100;
    }

    if (totalRoomTime > 0)
    {
        roomUtilization =
            (double)busyRoomTime /
            totalRoomTime * 100;
    }

    cout << fixed << setprecision(2);

    cout << "\n========================================\n";
    cout << "          SIMULATION ANALYTICS          \n";
    cout << "========================================\n";

    cout << "Total Patients          : "
         << totalPatients << endl;

    cout << "Completed Patients      : "
         << completedPatients << endl;

    cout << "Waiting Patients        : "
         << waitingPatients << endl;

    cout << "Patients In Treatment   : "
         << treatingPatients << endl;

    cout << "Average Waiting Time    : "
         << averageWaitingTime << endl;

    cout << "Maximum Waiting Time    : "
         << maximumWaitingTime << endl;

    cout << "Total Critical Patients : "
         << criticalPatients << endl;

    cout << "Critical Response Time  : ";

    if (treatedCriticalPatients > 0)
        cout << criticalResponseTime << endl;
    else
        cout << "N/A\n";

    cout << "Untreated Critical Patients: "
         << criticalPatients - treatedCriticalPatients
         << endl;

    cout << "Doctor Utilization      : "
         << doctorUtilization << "%\n";

    cout << "Room Utilization        : "
         << roomUtilization << "%\n";

    cout << "Excessive Waiting Patients: "
         << excessiveWaitingPatients << endl;

    cout << "Waiting Threshold       : "
         << WAITING_THRESHOLD << endl;

    cout << "Total Simulation Time   : "
         << currentTime << endl;

    cout << "========================================\n";
}

// ==========================================
// RESET ANALYTICS
// ==========================================

void resetAnalytics()
{
    busyDoctorTime = 0;
    busyRoomTime = 0;

    totalDoctorTime = 0;
    totalRoomTime = 0;
}
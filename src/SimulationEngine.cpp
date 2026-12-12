#include "SimulationEngine.h"
#include "PatientManager.h"
#include "PriorityQueue.h"
#include "PriorityEngine.h"
#include "TreatmentManager.h"
#include "ResourceAllocator.h"

using namespace std;

int currentTime = 0;

PriorityQueue waitingPatients;

// ==========================================
// OUTPUT FUNCTIONS
// ==========================================

void displaySimulationHeader()
{
    cout << "\n\n";
    cout << "====================================================\n";
    cout << "          SMART HOSPITAL EMERGENCY SYSTEM           \n";
    cout << "====================================================\n";

    cout << "              SIMULATION TIME: " << currentTime << endl;

    cout << "----------------------------------------------------\n";
}

void displayPatientArrival(Patient *patient)
{
    cout << "\n[ NEW PATIENT ARRIVAL ]\n";

    cout << "Patient ID : " << patient->id << endl;
    cout << "Name       : " << patient->name << endl;
    cout << "Severity   : " << patient->severity << endl;
    cout << "Requirement: " << patient->requirement << endl;
    cout << "Duration   : " << patient->treatmentDuration << endl;

    cout << "Patient added to waiting queue.\n";
}

void displayHospitalStatus()
{
    cout << "\n";
    cout << "====================================================\n";
    cout << "              CURRENT HOSPITAL STATUS               \n";
    cout << "====================================================\n";

    cout << "\n--- ACTIVE TREATMENTS ---\n";
    displayActiveTreatments();

    cout << "\n--- WAITING PATIENTS ---\n";
    waitingPatients.display();

    cout << "\n--- AVAILABLE DOCTORS ---\n";
    displayDoctors(freeDoctors);

    cout << "\n--- BUSY DOCTORS ---\n";
    displayDoctors(busyDoctors);

    cout << "\n--- ROOM STATUS ---\n";
    displayRooms();

    cout << "\n====================================================\n";
}

void displaySimulationFailure()
{
    cout << "\n";
    cout << "====================================================\n";
    cout << "              SIMULATION WARNING                    \n";
    cout << "====================================================\n";

    cout << "Some patients could not be treated.\n";
    cout << "No compatible available doctor or room.\n";

    cout << "\nRemaining Waiting Patients:\n";

    waitingPatients.display();

    cout << "====================================================\n";
}

void displaySimulationEnd()
{
    cout << "\n";
    cout << "====================================================\n";
    cout << "                SIMULATION FINISHED                 \n";
    cout << "====================================================\n";
}

// ==========================================
// SIMULATION LOGIC FUNCTIONS
// ==========================================

// Sort Patients According to Arrival Time

void sortPatients(vector<PatientRecord> &patients)
{
    for (int i = 0; i < patients.size() - 1; i++)
    {
        for (int j = 0; j < patients.size() - i - 1; j++)
        {
            if (patients[j].arrivalTime > patients[j + 1].arrivalTime)
            {
                PatientRecord temp = patients[j];

                patients[j] = patients[j + 1];

                patients[j + 1] = temp;
            }
        }
    }
}

// Process Patient Arrival

void processArrivals(int id, string name,
                     int severity, string requirement,
                     int duration)
{
    if (!insertPatient(id, name, severity,
                       requirement, currentTime))
        return;

    Patient *patient = searchPatient(id);

    if (patient != nullptr)
    {
        patient->treatmentDuration = duration;

        calculatePriority(patient, currentTime);

        waitingPatients.insert(patient);

        displayPatientArrival(patient);
    }
}

// Update Patient Priorities

void updatePriorities()
{
    waitingPatients.rebuild(currentTime);
}

// Assign Waiting Patients

void assignWaitingPatients()
{
    int total = waitingPatients.size;

    for (int i = 0; i < total; i++)
    {
        Patient *patient = waitingPatients.removeMax();

        if (patient == nullptr)
            continue;

        if (!startTreatment(patient, currentTime))
        {
            waitingPatients.insert(patient);
        }
    }
}

// Check Treatment Completion

void processCompletions()
{
    checkCompletedTreatments(currentTime);
}

// ==========================================
// MAIN SIMULATION FUNCTION
// ==========================================

void runSimulation(string filename)
{
    vector<PatientRecord> patients;

    if (!loadPatientData(filename, patients))
        return;

    sortPatients(patients);

    currentTime = 0;

    int index = 0;

    while (index < patients.size() ||
           waitingPatients.size > 0 ||
           activeTreatments != nullptr)
    {
        // Display Header
        displaySimulationHeader();

        // Process New Arrivals

        while (index < patients.size() &&
               patients[index].arrivalTime <= currentTime)
        {
            PatientRecord p = patients[index];

            processArrivals(
                p.id,
                p.name,
                p.severity,
                p.requirement,
                p.duration);

            index++;
        }

        // Process Completions

        processCompletions();

        // Update Priorities

        updatePriorities();

        // Assign Doctors and Rooms

        assignWaitingPatients();

        // Display Current Hospital Status

        displayHospitalStatus();

        // Check Unavailable Resources

        if (index == patients.size() &&
            activeTreatments == nullptr &&
            waitingPatients.size > 0)
        {
            displaySimulationFailure();
            break;
        }

        // Move to Next Simulation Time

        currentTime++;
    }

    displaySimulationEnd();
}

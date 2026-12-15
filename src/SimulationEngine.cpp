#include "SimulationEngine.h"
#include "PatientManager.h"
#include "PriorityQueue.h"
#include "PriorityEngine.h"
#include "TreatmentManager.h"
#include "ResourceAllocator.h"
#include "DataLoader.h"
#include "ConstraintValidator.h"
#include "Analytics.h"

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

    cout << "\n--- BUSY / UNAVAILABLE DOCTORS ---\n";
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
    int total = patients.size();

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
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

void sortEvents(vector<Event> &events)
{
    int total = events.size();

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (events[j].time > events[j + 1].time)
            {
                Event temp = events[j];

                events[j] = events[j + 1];

                events[j + 1] = temp;
            }
        }
    }
}

void processEvents(vector<Event> &events, int &eventIndex)
{
    while (eventIndex < events.size() &&
           events[eventIndex].time <= currentTime)
    {
        Event event = events[eventIndex];

        cout << "\n========== EVENT OCCURRED ==========\n";
        cout << "Time: " << currentTime << endl;
        cout << "Type: " << event.type << endl;

        if (event.type == "ARRIVAL")
        {
            processArrivals(
                event.patientId,
                event.patientName,
                event.severity,
                event.requirement,
                event.duration);
        }

        else if (event.type == "SEVERITY_CHANGE")
        {
            if (updatePatientSeverity(event.patientId, event.severity))
                cout << "Patient severity updated successfully.\n";
            else
                cout << "Severity update failed.\n";
        }

        else if (event.type == "DOCTOR_UNAVAILABLE")
        {
            if (updateDoctorAvailability(event.resourceId, false))
                cout << "Doctor unavailability updated.\n";
            else
                cout << "Doctor availability update failed.\n";
        }

        else if (event.type == "DOCTOR_AVAILABLE")
        {
            if (updateDoctorAvailability(event.resourceId, true))
                cout << "Doctor availability updated.\n";
            else
                cout << "Doctor availability update failed.\n";
        }

        else if (event.type == "ROOM_UNAVAILABLE")
        {
            if (updateRoomAvailability(event.resourceId, false))
                cout << "Room unavailability updated.\n";
            else
                cout << "Room availability update failed.\n";
        }

        else if (event.type == "ROOM_AVAILABLE")
        {
            if (updateRoomAvailability(event.resourceId, true))
                cout << "Room availability updated.\n";
            else
                cout << "Room availability update failed.\n";
        }

        else
        {
            cout << "Unknown event type.\n";
        }

        eventIndex++;
    }
}

// Process Patient Arrival

void processArrivals(int id, string name,
                     int severity, string requirement,
                     int duration)
{
    if (duration <= 0)
    {
        cout << "Invalid treatment duration.\n";
        return;
    }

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
    vector<Patient *> pendingPatients;

    int total = waitingPatients.size;

    for (int i = 0; i < total; i++)
    {
        Patient *patient = waitingPatients.removeMax();

        if (patient == nullptr)
            continue;

        if (!startTreatment(patient, currentTime))
        {
            pendingPatients.push_back(patient);
        }
    }

    for (Patient *patient : pendingPatients)
    {
        waitingPatients.insert(patient);
    }
}

// Check Treatment Completion

void processCompletions()
{
    checkCompletedTreatments(currentTime);
}

// Reset Simulation

void resetSimulation()
{
    waitingPatients.clear();

    clearTreatments();

    clearPatients();

    clearResources();

    resetAnalytics();

    currentTime = 0;
}
// ==========================================
// MAIN SIMULATION FUNCTION
// ==========================================

void runSimulation(string filename, string eventFilename)
{
    vector<PatientRecord> patients;
    vector<Event> events;

    if (!loadPatientData(filename, patients))
        return;

    if (!loadEventData(eventFilename, events))
    {
        cout << "Events loading failed.\n";
        return;
    }

    sortPatients(patients);
    sortEvents(events);

    currentTime = 0;

    int patientIndex = 0;
    int eventIndex = 0;

    while (patientIndex < patients.size() ||
           eventIndex < events.size() ||
           !waitingPatients.isEmpty() ||
           activeTreatments != nullptr)
    {
        displaySimulationHeader();

        // Complete existing treatments
        processCompletions();

        // Process normal patient arrivals
        while (patientIndex < patients.size() &&
               patients[patientIndex].arrivalTime <= currentTime)
        {
            PatientRecord p = patients[patientIndex];

            processArrivals(
                p.id,
                p.name,
                p.severity,
                p.requirement,
                p.duration);

            patientIndex++;
        }

        // Process dynamic events
        processEvents(events, eventIndex);

        // Recalculate priorities
        updatePriorities();

        // Assign available resources
        assignWaitingPatients();

        // Validate system constraints
        if (!validateConstraints())
        {
            cout << "Simulation stopped due to constraint violation.\n";
            return;
        }

        displayHospitalStatus();
        ;

        // Check whether simulation can continue
        if (activeTreatments == nullptr &&
            !waitingPatients.isEmpty() &&
            patientIndex >= patients.size() &&
            eventIndex >= events.size())
        {
            displaySimulationFailure();
            break;
        }

        if (activeTreatments == nullptr &&
            waitingPatients.isEmpty() &&
            patientIndex >= patients.size() &&
            eventIndex >= events.size())
        {
            break;
        }
        updateResourceUsage();
        currentTime++;
    }

    displaySimulationEnd();
    displaySimulationEnd();

    displayAnalytics(currentTime);
}
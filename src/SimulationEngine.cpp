#include "SimulationEngine.h"
#include "PatientManager.h"
#include "PriorityQueue.h"
#include "PriorityEngine.h"
#include "TreatmentManager.h"
#include "ResourceAllocator.h"
#include "DataLoader.h"
#include "ConstraintValidator.h"
#include "Analytics.h"
#include <limits>

using namespace std;

int currentTime = 0;

PriorityQueue waitingPatients;

// Output Functions

void displayPatientArrival(Patient *patient)
{
    cout << "[Time " << currentTime << "] ARRIVAL | P"
         << patient->id
         << " | " << patient->name
         << " | Severity: " << patient->severity
         << " | " << patient->requirement
         << " | Duration: " << patient->treatmentDuration
         << endl;
}

void displayHospitalStatus()
{
    cout << "\n========== HOSPITAL STATUS ==========\n";

    cout << "\n--- ACTIVE TREATMENTS ---\n";
    displayActiveTreatments();

    cout << "\n--- WAITING PATIENTS ---\n";
    waitingPatients.display();

    cout << "\n--- DOCTORS ---\n";
    displayDoctors(doctorRoot);

    // cout << "\n--- ROOMS ---\n";
    // displayRooms();
}

void displaySimulationFailure()
{
    cout << "\n[WARNING] Some patients could not be treated.\n";
    cout << "No compatible available doctor or room.\n";

    waitingPatients.display();
}

void displaySimulationEnd()
{
    cout << "\n========== SIMULATION FINISHED ==========\n";
}

void displayInteractiveMenu()
{
    cout << "\n========== TIME: "
         << currentTime << " ==========\n";

    cout << "1. Add Patient\n";
    cout << "2. Add Doctor\n";
    cout << "3. Next Time Unit\n";
    cout << "4. Run Until Completion\n";
    cout << "5. Exit Simulation\n";

    cout << "Enter choice: ";
}

// Sorting Functions

void sortPatients(vector<PatientRecord> &patients)
{
    int n = patients.size();

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (patients[j].arrivalTime >
                patients[j + 1].arrivalTime)
            {
                swap(patients[j], patients[j + 1]);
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

// Patient Arrival

bool processArrivals(int id, string name,
                     int severity, string requirement,
                     int duration)
{
    if (duration <= 0)
    {
        cout << "Invalid treatment duration.\n";
        return false;
    }

    if (!insertPatient(id, name, severity,
                       requirement, currentTime))
        return false;

    Patient *patient = searchPatient(id);

    if (patient == nullptr)
        return false;

    patient->treatmentDuration = duration;

    calculatePriority(patient, currentTime);

    if (!waitingPatients.insert(patient))
        return false;

    displayPatientArrival(patient);

    return true;
}

// Event Processing

bool processEvents(vector<Event> &events, int &eventIndex)
{
    while (eventIndex < events.size() &&
           events[eventIndex].time <= currentTime)
    {
        Event event = events[eventIndex];

        bool success = false;

        if (event.type == "ARRIVAL")
        {
            success = processArrivals(
                event.patientId,
                event.patientName,
                event.severity,
                event.requirement,
                event.duration);
        }

        else if (event.type == "SEVERITY_CHANGE")
        {
            success = updatePatientSeverity(
                event.patientId,
                event.severity);

            if (success)
            {
                cout << "[Time " << currentTime
                     << "] EVENT | P" << event.patientId
                     << " | New Severity: "
                     << event.severity << endl;
            }
        }

        else if (event.type == "DOCTOR_UNAVAILABLE" ||
                 event.type == "DOCTOR_AVAILABLE")
        {
            bool available =
                event.type == "DOCTOR_AVAILABLE";

            success = updateDoctorAvailability(
                event.resourceId, available);

            if (success)
            {
                cout << "[Time " << currentTime
                     << "] EVENT | D" << event.resourceId
                     << " | " << event.type << endl;
            }
        }

        else if (event.type == "ROOM_UNAVAILABLE" ||
                 event.type == "ROOM_AVAILABLE")
        {
            bool available =
                event.type == "ROOM_AVAILABLE";

            success = updateRoomAvailability(
                event.resourceId, available);

            if (success)
            {
                cout << "[Time " << currentTime
                     << "] EVENT | R" << event.resourceId
                     << " | " << event.type << endl;
            }
        }

        else
        {
            cout << "Unknown event type.\n";
        }

        if (!success)
        {
            cout << "Event failed: " << event.type
                 << " at time " << currentTime << endl;

            return false;
        }

        eventIndex++;

        if (!validateConstraints())
            return false;
    }

    return true;
}

// Input Handling

bool readInput(int &value)
{
    if (cin >> value)
        return true;

    if (!cin.eof())
    {
        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Invalid input.\n";

    return false;
}

// Requirement Selection

string selectRequirement()
{
    string requirements[] = {
        "General", "Emergency", "Cardiology",
        "Surgery", "Neurology"};

    for (int i = 0; i < 5; i++)
        cout << i + 1 << ". " << requirements[i] << endl;

    int choice;

    cout << "Select requirement: ";

    if (!readInput(choice) || choice < 1 || choice > 5)
        return "";

    return requirements[choice - 1];
}

// Reserve IDs for all scheduled patients, including future arrivals.
static int lastPatientId = 0;
static int lastDoctorId = 0;

static void initializeLiveIds(
    const vector<PatientRecord> &patients,
    const vector<Event> &events)
{
    lastPatientId = 0;
    lastDoctorId = 0;

    for (auto &p : patients)
    {
        if (p.id > lastPatientId)
            lastPatientId = p.id;
    }

    for (auto &e : events)
    {
        if (e.type == "ARRIVAL" && e.patientId > lastPatientId)
            lastPatientId = e.patientId;
    }
    // the right most id in bst has the hghest value in bst
    Doctor *temp = doctorRoot;

    while (temp != nullptr)
    {
        lastDoctorId = temp->id;
        temp = temp->right;
    }
}

void addLivePatient()
{
    string name, requirement;
    int severity, duration;

    cout << "Enter Patient Name: ";
    getline(cin >> ws, name);

    cout << "Enter Severity (1-5): ";

    if (!readInput(severity) || severity < 1 || severity > 5)
    {
        cout << "Invalid severity.\n";
        return;
    }

    requirement = selectRequirement();

    if (requirement.empty())
        return;

    cout << "Enter Treatment Duration: ";

    if (!readInput(duration) || duration <= 0)
    {
        cout << "Invalid duration.\n";
        return;
    }

    int id = lastPatientId + 1;

    if (processArrivals(id, name, severity, requirement, duration))
        lastPatientId = id;
    else
        cout << "Patient could not be added.\n";
}
// Live Doctor Addition

void addLiveDoctor()
{
    string name, requirement;

    cout << "Enter Doctor Name: ";
    if (!getline(cin >> ws, name))
        return;

    requirement = selectRequirement();

    if (requirement.empty())
        return;

    int id = lastDoctorId + 1;

    vector<string> capabilities = {requirement};

    addDoctor(id, name, capabilities);

    lastDoctorId = id;

    cout << "Doctor D" << id << " added.\n";
}
// Priority Update

void updatePriorities()
{
    waitingPatients.rebuild(currentTime);
}

// Resource Assignment

void assignWaitingPatients()
{
    vector<Patient *> pending;

    while (!waitingPatients.isEmpty())
    {
        Patient *p = waitingPatients.removeMax();

        if (!startTreatment(p, currentTime))
            pending.push_back(p);
    }

    for (Patient *p : pending)
        waitingPatients.insert(p);
}

// Treatment Completion

void processCompletions()
{
    checkCompletedTreatments(currentTime);
}

bool handleInteractiveMenu(bool &interactive)
{
    while (true)
    {
        displayInteractiveMenu();

        int choice;

        if (!readInput(choice))
        {
            if (cin.eof())
                return false;

            continue;
        }

        switch (choice)
        {
        case 1:
            addLivePatient();
            break;

        case 2:
            addLiveDoctor();
            break;

        case 3:
            return true;

        case 4:
            interactive = false;
            return true;

        case 5:
            displayHospitalStatus();
            displayAnalytics(currentTime);
            return false;

        default:
            cout << "Invalid choice.\n";
        }

        if (!validateConstraints())
            return false;
    }
}
// Common Simulation Logic

bool runSimulationMode(string filename,
                       string eventFilename,
                       bool interactive)
{
    vector<PatientRecord> patients;
    vector<Event> events;

    if (!loadPatientData(filename, patients) ||
        !loadEventData(eventFilename, events))
        return false;

    sortPatients(patients);
    sortEvents(events);

    if (interactive)
        initializeLiveIds(patients, events);

    currentTime = 0;
    int patientIndex = 0, eventIndex = 0;

    while (true)
    {
        checkCompletedTreatments(currentTime);

        while (patientIndex < patients.size() &&
               patients[patientIndex].arrivalTime <= currentTime)
        {
            PatientRecord &p = patients[patientIndex];

            if (!processArrivals(p.id, p.name, p.severity,
                                 p.requirement, p.duration))
                return false;

            patientIndex++;
        }

        if (!processEvents(events, eventIndex) ||
            !validateConstraints())
            return false;

        if (interactive && !handleInteractiveMenu(interactive))
            return false;

        waitingPatients.rebuild(currentTime);

        assignWaitingPatients();

        if (!validateConstraints())
            return false;

        if (!interactive &&
            patientIndex >= patients.size() &&
            eventIndex >= events.size() &&
            activeTreatments == nullptr)
        {
            if (!waitingPatients.isEmpty())
            {
                displaySimulationFailure();
                displayAnalytics(currentTime);
                return false;
            }

            break;
        }

        updateResourceUsage();
        currentTime++;
    }

    displaySimulationEnd();
    displayAnalytics(currentTime);

    return true;
}
// Automatic Simulation

bool runSimulation(string filename, string eventFilename)
{
    return runSimulationMode(filename, eventFilename, false);
}

// Interactive Simulation

void runInteractiveSimulation(string filename,
                              string eventFilename)
{
    runSimulationMode(filename, eventFilename, true);
}

void resetSimulation()
{
    waitingPatients.clear();

    clearTreatments();

    clearPatients();

    clearResources();

    resetAnalytics();

    currentTime = 0;
}
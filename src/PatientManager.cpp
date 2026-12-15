#include "PatientManager.h"

Patient *head = nullptr;

bool insertPatient(int id, string name, int severity,
                   string requirement, int currentTime)
{
    if (id <= 0 || currentTime < 0 ||
        severity < 1 || severity > 5 ||
        name.empty() || requirement.empty())
    {
        cout << "Invalid patient information." << endl;
        return false;
    }

    if (searchPatient(id) != nullptr)
    {
        cout << "Patient ID already exists." << endl;
        return false;
    }

    Patient *newPatient =
        new Patient(id, name, currentTime, severity, requirement);

    newPatient->next = head;
    head = newPatient;

    return true;
}

Patient *searchPatient(int id)
{
    Patient *temp = head;

    while (temp != nullptr)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return nullptr;
}
// we return the waiting ime bcz its used in priority calculation
int calculateWaitingTime(Patient *patient, int currentTime)
{
    if (patient == nullptr)
        return 0;

    int waiting;

    if (patient->treatmentStartTime != -1)
    {
        waiting = patient->treatmentStartTime -
                  patient->arrivalTime;
    }
    else
    {
        waiting = currentTime - patient->arrivalTime;
    }

    if (waiting < 0)
        waiting = 0;

    patient->waitingTime = waiting;

    return waiting;
}

void displayPatients(int currentTime)
{
    if (head == nullptr)
    {
        cout << "No patients in the list." << endl;
        return;
    }

    Patient *temp = head;

    while (temp != nullptr)
    {
        calculateWaitingTime(temp, currentTime);

        cout << "\nPatient ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Severity: " << temp->severity << endl;
        cout << "Requirement: " << temp->requirement << endl;
        cout << "Arrival Time: " << temp->arrivalTime << endl;
        cout << "Waiting Time: " << temp->waitingTime << endl;
        cout << "Priority: " << temp->priorityScore << endl;
        cout << "Status: " << temp->status << endl;
        cout << "------------------------" << endl;

        temp = temp->next;
    }
}

bool updatePatientSeverity(int id, int newSeverity)
{
    Patient *temp = searchPatient(id);

    if (temp == nullptr)
    {
        cout << "Patient not found." << endl;
        return false;
    }

    if (newSeverity < 1 || newSeverity > 5)
    {
        cout << "Invalid severity." << endl;
        return false;
    }

    if (temp->status != "Waiting")
    {
        cout << "Patient is not waiting." << endl;
        return false;
    }

    temp->severity = newSeverity;

    return true;
}

bool updatePatientRequirement(int id, string newRequirement)
{
    Patient *temp = searchPatient(id);

    if (temp == nullptr || newRequirement.empty())
        return false;

    if (temp->status != "Waiting")
        return false;

    temp->requirement = newRequirement;

    return true;
}

bool deletePatient(int id)
{
    Patient *temp = head;
    Patient *previous = nullptr;

    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            if (temp->status == "Waiting" ||
                temp->status == "In Treatment")
            {
                cout << "Cannot delete an active patient." << endl;
                return false;
            }

            if (previous == nullptr)
                head = temp->next;
            else
                previous->next = temp->next;

            delete temp;

            return true;
        }

        previous = temp;
        temp = temp->next;
    }

    return false;
}

// remove all pateints from list and relaese memory
void clearPatients()
{
    while (head != nullptr)
    {
        Patient *temp = head;
        head = head->next;
        delete temp;
    }
}
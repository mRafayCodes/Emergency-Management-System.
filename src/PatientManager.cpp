
#include "PatientManager.h"
#include <iostream>
using namespace std;

Patient* head = nullptr;

// Insert patient
bool insertPatient(int id, string name, int severity,
                   string requirement, int currentTime)
{
    if (searchPatient(id) != nullptr)
    {
        cout << "Patient ID already exists." << endl;
        return false;
    }

    if (id <= 0 || currentTime < 0 ||
        severity < 1 || severity > 5 ||
        name.empty() || requirement.empty())
    {
        cout << "Invalid patient information." << endl;
        return false;
    }

    Patient* newPatient =
        new Patient(id, name, currentTime, severity, requirement);

    newPatient->next = head;
    head = newPatient;

    cout << "Patient added successfully." << endl;

    return true;
}

// Calculate waiting time


int calculateWaitingTime(Patient* patient, int currentTime)
{
    if (patient == nullptr)
        return 0;

    if (patient->treatmentStartTime != -1)
    {
        return patient->treatmentStartTime -
               patient->arrivalTime;
    }

    return currentTime - patient->arrivalTime;
}


// Display patients

void displayPatients(int currentTime)
{
    if (head == nullptr)
    {
        cout << "No patients in the list." << endl;
        return;
    }

    Patient* temp = head;

    while (temp != nullptr)
    {
        temp->waitingTime =
            calculateWaitingTime(temp, currentTime);

        cout << "\nPatient ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Arrival Time: " << temp->arrivalTime << endl;
        cout << "Waiting Time: " << temp->waitingTime << endl;
        cout << "Status: " << temp->status << endl;

        cout << "-------------------" << endl;

        temp = temp->next;
    }
}


// Search patient
Patient* searchPatient(int id)
{
    Patient* temp = head;

    while (temp != nullptr)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return nullptr;
}

// Update patient severity
bool updatePatientSeverity(int id, int newSeverity)
{
    Patient* temp = searchPatient(id);

    if (temp == nullptr)
    {
        cout << "Patient not found." << endl;
        return false;
    }

    if (newSeverity < 1 || newSeverity > 5)
    {
        cout << "Invalid severity. Enter 1 to 5." << endl;
        return false;
    }

    temp->severity = newSeverity;

    cout << "Patient severity updated successfully." << endl;

    return true;
}

// Update treatment requirement
bool updatePatientRequirement(int id, string newRequirement)
{
    Patient* temp = searchPatient(id);

    if (temp == nullptr)
    {
        cout << "Patient not found." << endl;
        return false;
    }

    if (newRequirement.empty())
    {
        cout << "Requirement cannot be empty." << endl;
        return false;
    }

    temp->requirement = newRequirement;

    cout << "Patient requirement updated successfully." << endl;

    return true;
}

// Delete patient
bool deletePatient(int id)
{
    Patient* temp = head;
    Patient* previous = nullptr;

    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            // Do not delete a patient receiving treatment
            if (temp->status == "In Treatment")
            {
                cout << "Cannot delete patient in treatment." << endl;
                return false;
            }

            if (previous == nullptr)
                head = temp->next;
            else
                previous->next = temp->next;

            delete temp;

            cout << "Patient deleted successfully." << endl;
            return true;
        }

        previous = temp;
        temp = temp->next;
    }

    cout << "Patient not found." << endl;
    return false;
}


#include "PatientManager.h"
#include <iostream>
using namespace std;

Patient* head = nullptr;

// Insert patient
void insertPatient(int i, string n, int arrival, int s, string req)
{
    Patient* newPatient = new Patient(i, n, arrival, s, req);

    newPatient->next = head;
    head = newPatient;
}

// Display patients
void displayPatients()
{
    if (head == nullptr)
    {
        cout << "No patients in the list." << endl;
        return;
    }

    Patient* temp = head;

    while (temp != nullptr)
    {
        cout << "Patient ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Severity: " << temp->severity << endl;
        cout << "Status: " << temp->status << endl;

        cout << "-----------------" << endl;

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
        {
            return temp;
        }

        temp = temp->next;
    }

    return nullptr;
}

// Update patient
void updatePatient(int id)
{
    Patient* temp = searchPatient(id);

    if (temp == nullptr)
    {
        cout << "Patient not found." << endl;
        return;
    }

    int choice;

    while (true)
    {
        cout << "\n1. Update Severity" << endl;
        cout << "2. Update Status" << endl;
        cout << "3. Update Requirement" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "New severity: ";
                cin >> temp->severity;
                break;

            case 2:
                cout << "New status: ";
                cin >> temp->status;
                break;

            case 3:
                cout << "New requirement: ";
                cin >> temp->requirement;
                break;

            case 4:
                return;

            default:
                cout << "Invalid choice. Try again." << endl;
        }
    }
}

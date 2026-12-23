#include "TreatmentManager.h"
#include "ResourceAllocator.h"
#include "PatientManager.h"

using namespace std;

Treatment *activeTreatments = nullptr;

void displayTreatmentStarted(Patient *patient, int currentTime)
{
    cout << "[Time " << currentTime << "] STARTED | P"
         << patient->id
         << " | " << patient->name
         << " | End: " << patient->treatmentEndTime;

    displayPatientResources(patient->id);
}

void displayTreatmentCompleted(Patient *patient, int currentTime)
{
    cout << "[Time " << currentTime << "] COMPLETED | P"
         << patient->id
         << " | " << patient->name
         << " | Resources Released\n";
}

void displayActiveTreatments()
{
    if (activeTreatments == nullptr)
    {
        cout << "No active treatments.\n";
        return;
    }

    Treatment *temp = activeTreatments;

    while (temp != nullptr)
    {
        cout << "P" << temp->patient->id
             << " | " << temp->patient->name
             << " | Start: " << temp->patient->treatmentStartTime
             << " | End: " << temp->patient->treatmentEndTime
             << endl;

        temp = temp->next;
    }
}

bool startTreatment(Patient *patient, int currentTime)
{
    if (patient == nullptr ||
        patient->status != "Waiting" ||
        patient->treatmentDuration <= 0 ||
        currentTime < patient->arrivalTime)
        return false;

    if (!assignResources(patient->id, patient->requirement))
        return false;

    patient->treatmentStartTime = currentTime;

    patient->treatmentEndTime =
        currentTime + patient->treatmentDuration;

    calculateWaitingTime(patient, currentTime);

    patient->status = "In Treatment";

    Treatment *node = new Treatment;

    node->patient = patient;
    node->next = activeTreatments;
    activeTreatments = node;

    displayTreatmentStarted(patient, currentTime);

    return true;
}

void checkCompletedTreatments(int currentTime)
{
    Treatment *temp = activeTreatments;
    Treatment *prev = nullptr;

    while (temp != nullptr)
    {
        if (currentTime >= temp->patient->treatmentEndTime &&
            releaseResources(temp->patient->id))
        {
            temp->patient->status = "Completed";

            displayTreatmentCompleted(temp->patient, currentTime);

            if (prev == nullptr)
                activeTreatments = temp->next;
            else
                prev->next = temp->next;

            Treatment *completed = temp;
            temp = temp->next;

            delete completed;
        }
        else
        {
            prev = temp;
            temp = temp->next;
        }
    }
}

void clearTreatments()
{
    while (activeTreatments != nullptr)
    {
        Treatment *temp = activeTreatments;
        activeTreatments = activeTreatments->next;

        delete temp;
    }
}
#include "TreatmentManager.h"
#include "ResourceAllocator.h"

using namespace std;

Treatment *activeTreatments = nullptr;

// ==========================================
// OUTPUT FUNCTIONS
// ==========================================

void displayTreatmentStarted(Patient *patient, int currentTime)
{
    cout << "\n";
    cout << "+--------------------------------------+\n";
    cout << "|          TREATMENT STARTED           |\n";
    cout << "+--------------------------------------+\n";

    cout << "Patient ID : " << patient->id << endl;
    cout << "Name       : " << patient->name << endl;
    cout << "Severity   : " << patient->severity << endl;
    cout << "Required   : " << patient->requirement << endl;

    displayPatientResources(patient->id);

    cout << "Start Time : " << currentTime << endl;
    cout << "End Time   : " << patient->treatmentEndTime << endl;

    cout << "+--------------------------------------+\n";
}

void displayTreatmentCompleted(int patientId, string patientName)
{
    cout << "\n";
    cout << "+--------------------------------------+\n";
    cout << "|         TREATMENT COMPLETED          |\n";
    cout << "+--------------------------------------+\n";

    cout << "Patient ID : " << patientId << endl;
    cout << "Patient    : " << patientName << endl;
    cout << "Status     : Completed\n";

    cout << "Doctor and Room released successfully.\n";

    cout << "+--------------------------------------+\n";
}

void displayActiveTreatments()
{
    if (activeTreatments == nullptr)
    {
        cout << "No active treatments.\n";
        return;
    }

    Treatment *temp = activeTreatments;

    cout << "\n===== ACTIVE TREATMENTS =====\n";

    while (temp != nullptr)
    {
        cout << "Patient ID   : " << temp->patient->id << endl;
        cout << "Patient Name : " << temp->patient->name << endl;
        cout << "Start Time   : " << temp->startTime << endl;
        cout << "End Time     : " << temp->endTime << endl;
        cout << "Status       : " << temp->patient->status << endl;

        cout << "----------------------------------\n";

        temp = temp->next;
    }
}

// ==========================================
// TREATMENT LOGIC FUNCTIONS
// ==========================================

bool startTreatment(Patient *patient, int currentTime)
{
    if (patient == nullptr)
        return false;

    // Check if patient is already under treatment

    Treatment *temp = activeTreatments;

    while (temp != nullptr)
    {
        if (temp->patient->id == patient->id)
            return false;

        temp = temp->next;
    }

    if (patient->status != "Waiting")
        return false;

    // Check treatment duration

    if (patient->treatmentDuration <= 0)
        return false;

    // Assign doctor and room

    if (!assignResources(patient->id, patient->requirement))
        return false;

    // Update patient information

    patient->treatmentStartTime = currentTime;

    patient->treatmentEndTime =
        currentTime + patient->treatmentDuration;

    patient->status = "In Treatment";

    Treatment *newTreatment = new Treatment;

    newTreatment->patient = patient;
    newTreatment->startTime = currentTime;
    newTreatment->endTime = patient->treatmentEndTime;

    addActiveTreatment(newTreatment);

    displayTreatmentStarted(patient, currentTime);

    return true;
}

void addActiveTreatment(Treatment *treatment)
{
    if (treatment == nullptr)
        return;

    treatment->next = activeTreatments;
    activeTreatments = treatment;
}

bool completeTreatment(int patientId)
{
    Treatment *temp = activeTreatments;
    Treatment *prev = nullptr;

    while (temp != nullptr)
    {
        if (temp->patient->id == patientId)
        {

            string patientName = temp->patient->name;

            // Release doctor and room

            if (!releaseResources(patientId))
                return false;

            // Update patient status

            temp->patient->status = "Completed";

            // Remove treatment node

            if (prev == nullptr)
                activeTreatments = temp->next;
            else
                prev->next = temp->next;

            // Delete node

            delete temp;

            // Display completion information

            displayTreatmentCompleted(patientId, patientName);

            return true;
        }

        prev = temp;
        temp = temp->next;
    }

    return false;
}

void checkCompletedTreatments(int currentTime)
{
    Treatment *temp = activeTreatments;

    while (temp != nullptr)
    {
        Treatment *nextTreatment = temp->next;

        if (currentTime >= temp->endTime)
        {
            completeTreatment(temp->patient->id);
        }

        temp = nextTreatment;
    }
}

#include "ConstraintValidator.h"
#include "Models.h"
#include "PatientManager.h"
#include "ResourceAllocator.h"
#include "TreatmentManager.h"
#include "SimulationEngine.h"

// Doctor Constraints

bool validateDoctorTree(Doctor *root)
{
    if (root == nullptr)
        return true;

    if (root->currentPatientId != -1)
    {
        if (root->available)
            return false;

        Patient *patient = searchPatient(root->currentPatientId);

        if (patient == nullptr ||
            patient->status != "In Treatment")
            return false;

        bool compatible = false;

        for (string capability : root->capabilities)
        {
            if (capability == patient->requirement)
            {
                compatible = true;
                break;
            }
        }

        if (!compatible)
            return false;
    }

    return validateDoctorTree(root->left) &&
           validateDoctorTree(root->right);
}

bool validateDoctorConstraints()
{
    return validateDoctorTree(doctorRoot);
}

int countAssignedDoctors(Doctor *root, int patientId)
{
    if (root == nullptr)
        return 0;

    int count = (root->currentPatientId == patientId);

    return count +
           countAssignedDoctors(root->left, patientId) +
           countAssignedDoctors(root->right, patientId);
}

// Room Constraints
bool validateRoomConstraints()
{
    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == -1)
            continue;

        if (rooms[i].available)
            return false;

        Patient *patient = searchPatient(
            rooms[i].currentPatientId);

        if (patient == nullptr ||
            patient->status != "In Treatment")
            return false;

        bool compatible = false;

        for (string capability : rooms[i].capabilities)
        {
            if (capability == patient->requirement)
            {
                compatible = true;
                break;
            }
        }

        if (!compatible)
            return false;
    }

    return true;
}
// Treatment Constraints

bool validateTreatmentConstraints()
{
    Treatment *temp = activeTreatments;

    while (temp != nullptr)
    {
        Patient *patient = temp->patient;

        if (patient == nullptr)
            return false;

        if (patient->status != "In Treatment")
            return false;

        if (patient->treatmentStartTime < patient->arrivalTime)
            return false;

        if (patient->treatmentEndTime <= patient->treatmentStartTime)
            return false;

        int assignedDoctors =
            countAssignedDoctors(doctorRoot, patient->id);

        int assignedRooms = 0;

        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i].currentPatientId == patient->id)
                assignedRooms++;
        }

        if (assignedDoctors != 1 || assignedRooms != 1)
            return false;

        temp = temp->next;
    }

    return true;
}

// Patient Constraints

bool validatePatientConstraints()
{
    Patient *patient = head;

    while (patient != nullptr)
    {
        int queueCount = 0;
        int treatmentCount = 0;

        for (int i = 1; i <= waitingPatients.size; i++)
        {
            if (waitingPatients.arr[i] == patient)
                queueCount++;
        }

        Treatment *temp = activeTreatments;

        while (temp != nullptr)
        {
            if (temp->patient == patient)
                treatmentCount++;

            temp = temp->next;
        }

        if (patient->status == "Waiting")
        {
            if (queueCount != 1 || treatmentCount != 0)
                return false;
        }
        else if (patient->status == "In Treatment")
        {
            if (queueCount != 0 || treatmentCount != 1)
                return false;
        }
        else if (patient->status == "Completed")
        {
            if (queueCount != 0 || treatmentCount != 0)
                return false;
        }
        else
        {
            return false;
        }

        patient = patient->next;
    }

    return true;
}

// Main Constraint Validation

bool validateConstraints()
{
    if (!validateDoctorConstraints())
    {
        cout << "Constraint Violation: Doctor Constraints\n";
        return false;
    }

    if (!validateRoomConstraints())
    {
        cout << "Constraint Violation: Room Constraints\n";
        return false;
    }

    if (!validateTreatmentConstraints())
    {
        cout << "Constraint Violation: Treatment Constraints\n";
        return false;
    }

    if (!validatePatientConstraints())
    {
        cout << "Constraint Violation: Patient Constraints\n";
        return false;
    }

    return true;
}
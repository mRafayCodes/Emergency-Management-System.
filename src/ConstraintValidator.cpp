#include "ConstraintValidator.h"
#include "Models.h"
#include "PatientManager.h"
#include "ResourceAllocator.h"
#include "TreatmentManager.h"
#include "SimulationEngine.h"

// ==========================================
// DOCTOR CONSTRAINTS
// ==========================================

bool validateDoctorConstraints()
{
    Doctor *doctor = freeDoctors;

    while (doctor != nullptr)
    {
        if (!doctor->available ||
            doctor->currentPatientId != -1)
        {
            return false;
        }

        doctor = doctor->next;
    }

    doctor = busyDoctors;

    while (doctor != nullptr)
    {
        if (doctor->available)
            return false;

        if (doctor->currentPatientId != -1)
        {
            Patient *patient = searchPatient(
                doctor->currentPatientId);

            if (patient == nullptr ||
                patient->status != "In Treatment")
            {
                return false;
            }

            bool compatible = false;

            for (string capability : doctor->capabilities)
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

        doctor = doctor->next;
    }

    return true;
}

// ==========================================
// ROOM CONSTRAINTS
// ==========================================

bool validateRoomConstraints()
{
    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId != -1)
        {
            if (rooms[i].available)
                return false;

            Patient *patient = searchPatient(
                rooms[i].currentPatientId);

            if (patient == nullptr ||
                patient->status != "In Treatment")
            {
                return false;
            }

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
    }

    return true;
}

// ==========================================
// TREATMENT CONSTRAINTS
// ==========================================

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

        if (temp->startTime < patient->arrivalTime)
            return false;

        if (temp->endTime <= temp->startTime)
            return false;

        if (temp->startTime != patient->treatmentStartTime ||
            temp->endTime != patient->treatmentEndTime)
        {
            return false;
        }

        int assignedDoctors = 0;
        int assignedRooms = 0;

        Doctor *doctor = busyDoctors;

        while (doctor != nullptr)
        {
            if (doctor->currentPatientId == patient->id)
                assignedDoctors++;

            doctor = doctor->next;
        }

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

// ==========================================
// PATIENT CONSTRAINTS
// ==========================================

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
        // case 1: Patient is waiting in the queue
        if (patient->status == "Waiting")
        {
            if (queueCount != 1 || treatmentCount != 0)
                return false;
        }
        // case 2: Patient is currently in treatment
        else if (patient->status == "In Treatment")
        {
            if (queueCount != 0 || treatmentCount != 1)
                return false;
        }
        // case 3: Patient has completed treatment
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

// ==========================================
// MAIN CONSTRAINT VALIDATION
// ==========================================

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
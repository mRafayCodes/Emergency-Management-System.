#include "ResourceAllocator.h"
#include <iostream>

using namespace std;

// ==========================================
// GLOBAL VARIABLES
// ==========================================

Doctor *freeDoctors = nullptr;
Doctor *busyDoctors = nullptr;

Room *rooms = nullptr;
int roomCount = 0;

// ==========================================
// OUTPUT FUNCTIONS
// ==========================================

void displayPatientResources(int patientId)
{
    for (Doctor *temp = busyDoctors; temp != nullptr; temp = temp->next)
    {
        if (temp->currentPatientId == patientId)
        {
            cout << "Doctor : " << temp->name
                 << " (ID: " << temp->id << ")\n";
            break;
        }
    }

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == patientId)
        {
            cout << "Room   : " << rooms[i].id << endl;
            break;
        }
    }
}

// ==========================================
// DOCTOR MANAGEMENT
// ==========================================

void addDoctor(int id, string name, vector<string> capabilities)
{
    if (id <= 0 || name.empty() || capabilities.empty())
        return;

    if (searchDoctor(id) != nullptr)
        return;

    Doctor *doctor = new Doctor(id, name, capabilities);
    insertDoctor(freeDoctors, doctor);
}

// add doctor to the head of the list
void insertDoctor(Doctor *&head, Doctor *doctor)
{
    if (doctor == nullptr)
        return;

    doctor->next = head;
    head = doctor;
}

Doctor *searchDoctor(int id)
{
    Doctor *temp = freeDoctors;

    while (temp != nullptr)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    temp = busyDoctors;

    while (temp != nullptr)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return nullptr;
}

Doctor *removeDoctor(Doctor *&head, int doctorId)
{
    Doctor *temp = head;
    Doctor *prev = nullptr;

    while (temp != nullptr && temp->id != doctorId)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr)
        return nullptr;

    if (prev == nullptr)
        head = temp->next;
    else
        prev->next = temp->next;

    temp->next = nullptr;

    return temp;
}

void displayDoctors(Doctor *head)
{
    if (head == nullptr)
    {
        cout << "No doctors in the list.\n";
        return;
    }

    Doctor *temp = head;

    while (temp != nullptr)
    {
        cout << "\nDoctor ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;

        cout << "Capabilities: ";

        for (int i = 0; i < temp->capabilities.size(); i++)
        {
            cout << temp->capabilities[i] << " ";
        }

        cout << "\nStatus: ";

        if (temp->currentPatientId != -1)
            cout << "Busy";
        else if (temp->available)
            cout << "Available";
        else
            cout << "Unavailable";

        cout << "\nPatient ID: "
             << temp->currentPatientId << endl;

        temp = temp->next;
    }
}

bool updateDoctorAvailability(int doctorId, bool available)
{
    Doctor *doctor = searchDoctor(doctorId);

    if (doctor == nullptr)
        return false;

    if (doctor->currentPatientId != -1)
    {
        doctor->unavailableAfterTreatment = !available;
        return true;
    }

    if (doctor->available == available)
        return true;

    if (available)
    {
        doctor = removeDoctor(busyDoctors, doctorId);

        if (doctor == nullptr)
            return false;

        doctor->available = true;
        insertDoctor(freeDoctors, doctor);
    }
    else
    {
        doctor = removeDoctor(freeDoctors, doctorId);

        if (doctor == nullptr)
            return false;

        doctor->available = false;
        insertDoctor(busyDoctors, doctor);
    }

    return true;
}

// ==========================================
// ROOM MANAGEMENT
// ==========================================

void initializeRooms(int totalRooms)
{
    if (totalRooms < 0)
        return;

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId != -1)
            return;
    }

    delete[] rooms;

    rooms = nullptr;
    roomCount = totalRooms;

    if (roomCount == 0)
        return;

    rooms = new Room[roomCount];

    for (int i = 0; i < roomCount; i++)
    {
        rooms[i].id = i + 1;

        if (i % 4 == 0)
            rooms[i].capabilities = {"General", "Emergency"};

        else if (i % 4 == 1)
            rooms[i].capabilities = {"Cardiology"};

        else if (i % 4 == 2)
            rooms[i].capabilities = {"Surgery"};

        else
            rooms[i].capabilities = {"Neurology"};
    }
}

void displayRooms()
{
    if (rooms == nullptr || roomCount == 0)
    {
        cout << "No rooms initialized.\n";
        return;
    }

    for (int i = 0; i < roomCount; i++)
    {
        cout << "\nRoom ID      : " << rooms[i].id << endl;

        cout << "Capabilities : ";

        for (int j = 0; j < rooms[i].capabilities.size(); j++)
        {
            cout << rooms[i].capabilities[j] << " ";
        }

        cout << "\nStatus       : ";

        if (rooms[i].currentPatientId != -1)
            cout << "Busy";
        else if (rooms[i].available)
            cout << "Available";
        else
            cout << "Unavailable";

        cout << "\nPatient ID   : "
             << rooms[i].currentPatientId << endl;

        cout << "----------------------------------\n";
    }
}

bool updateRoomAvailability(int roomId, bool available)
{
    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].id == roomId)
        {
            if (rooms[i].currentPatientId != -1)
            {
                rooms[i].unavailableAfterTreatment = !available;
                return true;
            }

            rooms[i].available = available;

            return true;
        }
    }

    return false;
}

// ==========================================
// RESOURCE SEARCH FUNCTIONS
// ==========================================

Doctor *findAvailableDoctor(string requirement)
{
    Doctor *temp = freeDoctors;

    while (temp != nullptr)
    {
        if (temp->available && temp->currentPatientId == -1)
        {
            for (const string &capability : temp->capabilities)
            {
                if (capability == requirement)
                    return temp;
            }
        }

        temp = temp->next;
    }

    return nullptr;
}

Room *findAvailableRoom(string requirement)
{
    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].available && rooms[i].currentPatientId == -1)
        {
            for (int j = 0; j < rooms[i].capabilities.size(); j++)
            {
                if (rooms[i].capabilities[j] == requirement)
                    return &rooms[i];
            }
        }
    }

    return nullptr;
}

// ==========================================
// RESOURCE ALLOCATION
// ==========================================

bool assignResources(int patientId, string requirement)
{
    if (patientId <= 0 || requirement.empty())
        return false;

    Doctor *temp = busyDoctors;

    while (temp != nullptr)
    {
        if (temp->currentPatientId == patientId)
            return false;

        temp = temp->next;
    }

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == patientId)
            return false;
    }

    Doctor *doctor = findAvailableDoctor(requirement);
    Room *room = findAvailableRoom(requirement);

    if (doctor == nullptr || room == nullptr)
        return false;

    doctor = removeDoctor(freeDoctors, doctor->id);

    if (doctor == nullptr)
        return false;

    doctor->available = false;
    doctor->currentPatientId = patientId;

    insertDoctor(busyDoctors, doctor);

    room->available = false;
    room->currentPatientId = patientId;

    return true;
}

bool releaseResources(int patientId)
{
    if (patientId <= 0)
        return false;

    Doctor *doctor = busyDoctors;
    Room *room = nullptr;

    while (doctor != nullptr)
    {
        if (doctor->currentPatientId == patientId)
            break;

        doctor = doctor->next;
    }

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == patientId)
        {
            room = &rooms[i];
            break;
        }
    }

    if (doctor == nullptr || room == nullptr)
        return false;

    doctor = removeDoctor(busyDoctors, doctor->id);

    if (doctor == nullptr)
        return false;

    doctor->currentPatientId = -1;

    if (doctor->unavailableAfterTreatment == true)
        doctor->available = false;
    else
        doctor->available = true;
    // ye samjhna ha abhi
    doctor->unavailableAfterTreatment = false;

    if (doctor->available)
        insertDoctor(freeDoctors, doctor);
    else
        insertDoctor(busyDoctors, doctor);

    room->currentPatientId = -1;

    if (room->unavailableAfterTreatment == true)
        room->available = false;
    else
        room->available = true;

    room->unavailableAfterTreatment = false;

    return true;
}

void clearResources()
{
    while (freeDoctors != nullptr)
    {
        Doctor *temp = freeDoctors;
        freeDoctors = freeDoctors->next;
        delete temp;
    }

    while (busyDoctors != nullptr)
    {
        Doctor *temp = busyDoctors;
        busyDoctors = busyDoctors->next;
        delete temp;
    }

    delete[] rooms;

    rooms = nullptr;
    roomCount = 0;
}
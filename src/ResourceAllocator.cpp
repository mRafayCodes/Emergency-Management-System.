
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

void displayDoctorAdded()
{
    cout << "[SUCCESS] Doctor added successfully.\n";
}

void displayRoomsInitialized()
{
    cout << "[SUCCESS] " << roomCount
         << " rooms initialized successfully.\n";
}

void displayResourceAssignment()
{
    cout << "\n[RESOURCE ALLOCATION SUCCESSFUL]\n";
    cout << "Doctor and Room assigned successfully.\n";
}

void displayResourceRelease()
{
    cout << "\n[RESOURCE RELEASED]\n";
    cout << "Doctor and Room are now available.\n";
}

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

    Doctor *newDoctor = new Doctor(id, name, capabilities);

    newDoctor->next = freeDoctors;
    freeDoctors = newDoctor;

    displayDoctorAdded();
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

void displayDoctors(Doctor *head)
{
    if (head == nullptr)
    {
        cout << "No doctors available.\n";
        return;
    }

    Doctor *temp = head;

    while (temp != nullptr)
    {
        cout << "\nDoctor ID : " << temp->id << endl;
        cout << "Name      : " << temp->name << endl;

        cout << "Capabilities: ";

        for (int i = 0; i < temp->capabilities.size(); i++)
        {
            cout << temp->capabilities[i] << " ";
        }

        cout << "\nAvailability: "
             << (temp->available ? "Available" : "Busy") << endl;

        temp = temp->next;
    }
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

void insertDoctor(Doctor *&head, Doctor *doctor)
{
    if (doctor == nullptr)
        return;

    doctor->next = head;
    head = doctor;
}

bool updateDoctorAvailability(int doctorId, bool available)
{
    Doctor *doctor = searchDoctor(doctorId);

    if (doctor == nullptr)
        return false;

    if (doctor->available == available)
        return false;

    if (available)
    {
        // Busy doctor cannot be released while treating a patient
        if (doctor->currentPatientId != -1)
            return false;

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
    if (totalRooms <= 0)
        return;

    delete[] rooms;

    rooms = new Room[totalRooms];
    roomCount = totalRooms;

    for (int i = 0; i < roomCount; i++)
    {
        rooms[i].id = i + 1;
        rooms[i].available = true;
        rooms[i].currentPatientId = -1;

        if (i % 4 == 0)
            rooms[i].capabilities = {"General", "Emergency"};

        else if (i % 4 == 1)
            rooms[i].capabilities = {"Cardiology"};

        else if (i % 4 == 2)
            rooms[i].capabilities = {"Surgery"};

        else
            rooms[i].capabilities = {"Neurology"};
    }

    displayRoomsInitialized();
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

        cout << "\nAvailability : "
             << (rooms[i].available ? "Available" : "Busy") << endl;

        cout << "Patient ID   : "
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
            if (rooms[i].available == available)
                return false;

            // Occupied room cannot be released during treatment
            if (available && rooms[i].currentPatientId != -1)
                return false;

            rooms[i].available = available;

            if (available)
                rooms[i].currentPatientId = -1;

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
        for (const string &capability : temp->capabilities)
        {
            if (capability == requirement)
                return temp;
        }

        temp = temp->next;
    }

    return nullptr;
}

Room *findAvailableRoom(string requirement)
{
    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].available)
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
    Doctor *doctor = findAvailableDoctor(requirement);

    if (doctor == nullptr)
        return false;

    Room *room = findAvailableRoom(requirement);

    if (room == nullptr)
        return false;

    // Assign doctor

    doctor = removeDoctor(freeDoctors, doctor->id);

    if (doctor == nullptr)
        return false;

    doctor->available = false;
    doctor->currentPatientId = patientId;

    insertDoctor(busyDoctors, doctor);

    // Assign room

    room->available = false;
    room->currentPatientId = patientId;

    displayResourceAssignment();

    return true;
}

// ==========================================
// RESOURCE RELEASE
// ==========================================

bool releaseResources(int patientId)
{
    Doctor *doctor = nullptr;
    Room *room = nullptr;

    // Find assigned doctor

    Doctor *temp = busyDoctors;

    while (temp != nullptr)
    {
        if (temp->currentPatientId == patientId)
        {
            doctor = temp;
            break;
        }

        temp = temp->next;
    }

    // Find assigned room

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == patientId)
        {
            room = &rooms[i];
            break;
        }
    }

    // Both resources must exist

    if (doctor == nullptr || room == nullptr)
        return false;

    // Release doctor

    doctor = removeDoctor(busyDoctors, doctor->id);

    doctor->available = true;
    doctor->currentPatientId = -1;

    insertDoctor(freeDoctors, doctor);

    // Release room

    room->available = true;
    room->currentPatientId = -1;

    displayResourceRelease();

    return true;
}

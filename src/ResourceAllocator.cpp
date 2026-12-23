#include "ResourceAllocator.h"
#include <iostream>

using namespace std;

Doctor *doctorRoot = nullptr;

Room *rooms = nullptr;
int roomCount = 0;

// Helper Functions

Doctor *findDoctorByPatient(Doctor *root, int patientId)
{
    if (root == nullptr)
        return nullptr;

    if (root->currentPatientId == patientId)
        return root;

    Doctor *doctor = findDoctorByPatient(root->left, patientId);

    if (doctor != nullptr)
        return doctor;

    return findDoctorByPatient(root->right, patientId);
}

Doctor *findCompatibleDoctor(Doctor *root, string requirement)
{
    if (root == nullptr)
        return nullptr;

    Doctor *doctor = findCompatibleDoctor(root->left, requirement);

    if (doctor != nullptr)
        return doctor;

    if (root->available && root->currentPatientId == -1)
    {
        for (string capability : root->capabilities)
        {
            if (capability == requirement)
                return root;
        }
    }

    return findCompatibleDoctor(root->right, requirement);
}

// Display Functions to show hospital system

void displayPatientResources(int patientId)
{
    Doctor *doctor = findDoctorByPatient(doctorRoot, patientId);

    if (doctor != nullptr)
        cout << " | Doctor: D" << doctor->id;

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == patientId)
        {
            cout << " | Room: R" << rooms[i].id;
            break;
        }
    }

    cout << endl;
}

void displayDoctors(Doctor *root)
{
    if (root == nullptr)
        return;

    displayDoctors(root->left);

    cout << "D" << root->id
         << " | " << root->name << " | ";

    for (const string &capability : root->capabilities)
        cout << capability << " ";

    cout << "| ";

    if (root->currentPatientId != -1)
        cout << "Busy (P" << root->currentPatientId << ")";
    else if (root->available)
        cout << "Available";
    else
        cout << "Unavailable";

    cout << endl;

    displayDoctors(root->right);
}

// void displayRooms()
// {
//     if (rooms == nullptr || roomCount == 0)
//     {
//         cout << "No rooms initialized.\n";
//         return;
//     }

//     for (int i = 0; i < roomCount; i++)
//     {
//         cout << "R" << rooms[i].id << " | ";

//         for (string capability : rooms[i].capabilities)
//             cout << capability << " ";

//         cout << "| ";

//         if (rooms[i].currentPatientId != -1)
//             cout << "Busy (P" << rooms[i].currentPatientId << ")";
//         else if (rooms[i].available)
//             cout << "Available";
//         else
//             cout << "Unavailable";

//         cout << endl;
//     }
// }

// Doctor Management

void addDoctor(int id, string name, vector<string> capabilities)
{
    if (id <= 0 || name.empty() || capabilities.empty())
        return;

    if (searchDoctor(id) != nullptr)
        return;

    Doctor *doctor = new Doctor(id, name, capabilities);

    insertDoctor(doctorRoot, doctor);
}

void insertDoctor(Doctor *&root, Doctor *doctor)
{
    if (root == nullptr)
    {
        root = doctor;
        return;
    }

    if (doctor->id < root->id)
        insertDoctor(root->left, doctor);

    else if (doctor->id > root->id)
        insertDoctor(root->right, doctor);
}

Doctor *searchDoctor(int id)
{
    Doctor *current = doctorRoot;

    while (current != nullptr)
    {
        if (id == current->id)
            return current;

        if (id < current->id)
            current = current->left;
        else
            current = current->right;
    }

    return nullptr;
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

    doctor->available = available;

    return true;
}

Doctor *findAvailableDoctor(string requirement)
{
    return findCompatibleDoctor(doctorRoot, requirement);
}

void clearDoctors(Doctor *root)
{
    if (root == nullptr)
        return;

    clearDoctors(root->left);
    clearDoctors(root->right);

    delete root;
}

// Room Management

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

Room *findAvailableRoom(string requirement)
{
    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].available && rooms[i].currentPatientId == -1)
        {
            for (string capability : rooms[i].capabilities)
            {
                if (capability == requirement)
                    return &rooms[i];
            }
        }
    }

    return nullptr;
}

// Resource Allocation

bool assignResources(int patientId, string requirement)
{
    if (patientId <= 0 || requirement.empty())
        return false;

    if (findDoctorByPatient(doctorRoot, patientId) != nullptr)
        return false;

    for (int i = 0; i < roomCount; i++)
    {
        if (rooms[i].currentPatientId == patientId)
            return false;
    }

    Doctor *doctor = findAvailableDoctor(requirement);

    Room *room = findAvailableRoom(requirement);

    if (doctor == nullptr || room == nullptr)
        return false;

    doctor->available = false;
    doctor->currentPatientId = patientId;

    room->available = false;
    room->currentPatientId = patientId;

    return true;
}

bool releaseResources(int patientId)
{
    if (patientId <= 0)
        return false;

    Doctor *doctor = findDoctorByPatient(doctorRoot, patientId);

    Room *room = nullptr;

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

    doctor->currentPatientId = -1;
    doctor->available = !doctor->unavailableAfterTreatment;
    doctor->unavailableAfterTreatment = false;

    room->currentPatientId = -1;
    room->available = !room->unavailableAfterTreatment;
    room->unavailableAfterTreatment = false;

    return true;
}

void clearResources()
{
    clearDoctors(doctorRoot);

    doctorRoot = nullptr;

    delete[] rooms;

    rooms = nullptr;

    roomCount = 0;
}
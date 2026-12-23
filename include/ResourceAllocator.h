#ifndef RESOURCE_ALLOCATOR_H
#define RESOURCE_ALLOCATOR_H

#include "Models.h"

// Doctor Binary Search Tree
extern Doctor *doctorRoot;

// Room Dynamic Array
extern Room *rooms;
extern int roomCount;

// Display Functions
void displayDoctors(Doctor *root);
// void displayRooms();
void displayPatientResources(int patientId);

// Doctor Functions add doctors to binary search tree
void addDoctor(int id, string name, vector<string> capabilities);
void insertDoctor(Doctor *&root, Doctor *doctor);
Doctor *searchDoctor(int id);
bool updateDoctorAvailability(int doctorId, bool available);
Doctor *findAvailableDoctor(string requirement);
Doctor *findDoctorByPatient(Doctor *root, int patientId);
Doctor *findCompatibleDoctor(Doctor *root, string requirement);
void clearDoctors(Doctor *root);

// Room Functions : add rooms to the dynamic array
void initializeRooms(int totalRooms);
bool updateRoomAvailability(int roomId, bool available);
Room *findAvailableRoom(string requirement);

// Resource Allocation Functions
bool assignResources(int patientId, string requirement);
bool releaseResources(int patientId);
void clearResources();

#endif
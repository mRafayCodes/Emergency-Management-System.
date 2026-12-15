#ifndef RESOURCE_ALLOCATOR_H
#define RESOURCE_ALLOCATOR_H

#include "Models.h"

// Doctor Lists
extern Doctor *freeDoctors;
extern Doctor *busyDoctors;

// Room Dynamic Array
extern Room *rooms;
extern int roomCount;

// Doctor Functions
void addDoctor(int id, string name, vector<string> capabilities);
Doctor *searchDoctor(int id);
void displayDoctors(Doctor *head);
Doctor *removeDoctor(Doctor *&head, int doctorId);
void insertDoctor(Doctor *&head, Doctor *doctor);
bool updateDoctorAvailability(int doctorId, bool available);
Doctor *findAvailableDoctor(string requirement);

// Room Functions
void initializeRooms(int totalRooms);
void displayRooms();
bool updateRoomAvailability(int roomId, bool available);
Room *findAvailableRoom(string requirement);

// find compatible room and doctor for a patient and assign them and upate their availablity status
bool assignResources(int patientId, string requirement);
bool releaseResources(int patientId);

void displayPatientResources(int patientId);
void clearResources();
#endif
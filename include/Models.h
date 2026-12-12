#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Patient
{
    int id;
    string name;

    int arrivalTime;
    int severity;
    string requirement;

    int priorityScore;
    int waitingTime;

    int treatmentDuration;
    int treatmentStartTime;
    int treatmentEndTime;

    string status;
    int heapIndex;

    Patient *next;

    Patient(int i, string n, int arrival, int s, string req)
    {
        id = i;
        name = n;

        arrivalTime = arrival;
        severity = s;
        requirement = req;

        priorityScore = 0;
        waitingTime = 0;

        treatmentDuration = 0;
        treatmentStartTime = -1;
        treatmentEndTime = -1;

        status = "Waiting";
        heapIndex = -1;
        next = nullptr;
    }
};

struct Doctor
{
    int id;
    string name;
    vector<string> capabilities;

    bool available;
    int currentPatientId;

    Doctor *next;

    Doctor(int i = 0, string n = "", vector<string> caps = {})
    {
        id = i;
        name = n;
        capabilities = caps;

        available = true;
        currentPatientId = -1;

        next = nullptr;
    }
};

struct Room
{
    int id;
    vector<string> capabilities;

    bool available;
    int currentPatientId;
};

struct Treatment
{
    Patient *patient;

    int startTime;
    int endTime;

    Treatment *next;

    Treatment()
    {
        patient = nullptr;
        startTime = 0;
        endTime = 0;
        next = nullptr;
    }
};

#endif
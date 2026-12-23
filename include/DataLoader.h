#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include "Models.h"

struct PatientRecord
{
    int id;
    string name;
    int arrivalTime;
    int severity;
    string requirement;
    int duration;
};

bool loadPatientData(string filename, vector<PatientRecord> &patients);
bool loadEventData(string filename, vector<Event> &events);
bool loadResourceData(string filename);

#endif
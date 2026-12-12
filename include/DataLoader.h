#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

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

#endif
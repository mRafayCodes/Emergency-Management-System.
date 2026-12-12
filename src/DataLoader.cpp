#include "DataLoader.h"
#include <fstream>
#include <sstream>

bool loadPatientData(string filename, vector<PatientRecord> &patients)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Unable to open file.\n";
        return false;
    }

    string line;

    // Skip CSV header
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);

        PatientRecord patient;
        string value;

        getline(ss, value, ',');
        patient.id = stoi(value);

        getline(ss, patient.name, ',');

        getline(ss, value, ',');
        patient.arrivalTime = stoi(value);

        getline(ss, value, ',');
        patient.severity = stoi(value);

        getline(ss, patient.requirement, ',');

        getline(ss, value, ',');
        patient.duration = stoi(value);

        patients.push_back(patient);
    }

    file.close();

    cout << patients.size() << " patients loaded successfully.\n";

    return true;
}
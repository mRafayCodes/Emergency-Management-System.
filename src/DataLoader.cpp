#include "DataLoader.h"
#include "ResourceAllocator.h"
#include <fstream>
#include <sstream>

// ==========================================
// HELPER FUNCTIONS
// ==========================================

int readNumber(string value)
{
    if (value.empty())
        return 0;

    size_t position;

    int number = stoi(value, &position);

    if (position != value.size())
        throw invalid_argument("Invalid number");

    return number;
}

bool validPatientRecord(PatientRecord patient)
{
    return patient.id > 0 &&
           !patient.name.empty() &&
           patient.arrivalTime >= 0 &&
           patient.severity >= 1 &&
           patient.severity <= 5 &&
           !patient.requirement.empty() &&
           patient.duration > 0;
}

// ==========================================
// PATIENT DATA LOADING
// ==========================================

bool loadPatientData(string filename, vector<PatientRecord> &patients)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Unable to open patient file.\n";
        return false;
    }

    patients.clear();

    string line;

    // Skip CSV header
    getline(file, line);

    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
            continue;

        stringstream ss(line);

        PatientRecord patient;
        string value;

        try
        {
            getline(ss, value, ',');
            patient.id = readNumber(value);

            getline(ss, patient.name, ',');

            getline(ss, value, ',');
            patient.arrivalTime = readNumber(value);

            getline(ss, value, ',');
            patient.severity = readNumber(value);

            getline(ss, patient.requirement, ',');

            getline(ss, value, ',');
            patient.duration = readNumber(value);
        }
        catch (const exception &)
        {
            cout << "Invalid patient record: " << line << endl;
            continue;
        }

        if (!validPatientRecord(patient))
        {
            cout << "Invalid patient data: " << line << endl;
            continue;
        }

        bool duplicate = false;

        for (const PatientRecord &p : patients)
        {
            if (p.id == patient.id)
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            cout << "Duplicate patient ID: " << patient.id << endl;
            continue;
        }

        patients.push_back(patient);
    }

    file.close();

    cout << patients.size() << " patients loaded successfully.\n";

    return true;
}

// ==========================================
// EVENT DATA LOADING
// ==========================================

bool loadEventData(string filename, vector<Event> &events)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Unable to open events file.\n";
        return false;
    }

    events.clear();

    string line;

    // Skip CSV header
    getline(file, line);

    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
            continue;

        stringstream ss(line);

        Event event;
        string value;

        try
        {
            getline(ss, value, ',');
            event.time = readNumber(value);

            getline(ss, event.type, ',');

            getline(ss, value, ',');
            event.patientId = readNumber(value);

            getline(ss, event.patientName, ',');

            getline(ss, value, ',');
            event.severity = readNumber(value);

            getline(ss, event.requirement, ',');

            getline(ss, value, ',');
            event.duration = readNumber(value);

            getline(ss, value, ',');
            event.resourceId = readNumber(value);
        }
        catch (const exception &)
        {
            cout << "Invalid event record: " << line << endl;
            continue;
        }

        if (event.time < 0)
            continue;

        bool valid = false;

        if (event.type == "ARRIVAL")
        {
            valid = event.patientId > 0 &&
                    !event.patientName.empty() &&
                    event.severity >= 1 &&
                    event.severity <= 5 &&
                    !event.requirement.empty() &&
                    event.duration > 0;
        }
        else if (event.type == "SEVERITY_CHANGE")
        {
            valid = event.patientId > 0 &&
                    event.severity >= 1 &&
                    event.severity <= 5;
        }
        else if (event.type == "DOCTOR_AVAILABLE" ||
                 event.type == "DOCTOR_UNAVAILABLE" ||
                 event.type == "ROOM_AVAILABLE" ||
                 event.type == "ROOM_UNAVAILABLE")
        {
            valid = event.resourceId > 0;
        }

        if (!valid)
        {
            cout << "Invalid event data: " << line << endl;
            continue;
        }

        events.push_back(event);
    }

    file.close();

    cout << events.size() << " events loaded successfully.\n";

    return true;
}

// ==========================================
// RESOURCE DATA LOADING
// ==========================================

bool loadResourceData(string filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Unable to open resource file.\n";
        return false;
    }

    string line;

    // Skip CSV header
    getline(file, line);

    int totalRooms = 0;

    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
            continue;

        stringstream ss(line);

        string type;
        string value;
        string name;
        string capabilityData;

        getline(ss, type, ',');
        getline(ss, value, ',');
        getline(ss, name, ',');
        getline(ss, capabilityData, ',');

        int id;

        try
        {
            id = readNumber(value);
        }
        catch (const exception &)
        {
            cout << "Invalid resource record: " << line << endl;
            continue;
        }

        if (type == "DOCTOR")
        {
            vector<string> capabilities;

            stringstream cs(capabilityData);
            string capability;

            while (getline(cs, capability, '|'))
            {
                if (!capability.empty())
                    capabilities.push_back(capability);
            }

            addDoctor(id, name, capabilities);
        }
        else if (type == "ROOM" && id > 0)
        {
            totalRooms++;
        }
    }

    initializeRooms(totalRooms);

    file.close();

    cout << "Resources loaded successfully.\n";

    return true;
}
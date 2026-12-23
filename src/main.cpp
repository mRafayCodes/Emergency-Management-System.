#include "Models.h"
#include "SimulationEngine.h"
#include "PriorityEngine.h"
#include "DataLoader.h"
#include "Analytics.h"
#include <iostream>
#include <sstream>
#include <limits>

using namespace std;

int getChoice()
{
    int choice;

    if (!(cin >> choice))
    {
        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return -1;
    }

    return choice;
}

void displayMainMenu()
{
    cout << "\n===== SMART HOSPITAL SYSTEM =====\n"
         << "1. Severity First Strategy\n"
         << "2. Dynamic Aging Strategy\n"
         << "3. Compare Both Strategies\n"
         << "4. Interactive Simulation\n"
         << "5. Exit\n"
         << "Enter choice: ";
}

string selectDataset()
{
    cout << "\n===== SELECT DATASET =====\n"
         << "1. Small (10 Patients)\n"
         << "2. Medium (100 Patients)\n"
         << "3. Large (1000 Patients)\n"
         << "4. Complex Scenario\n"
         << "Enter choice: ";

    switch (getChoice())
    {
    case 1:
        return "data/patients_10.csv";
    case 2:
        return "data/patients_100.csv";
    case 3:
        return "data/patients_1000.csv";
    case 4:
        return "data/patients_complex.csv";
    default:
        cout << "Invalid dataset.\n";
        return "";
    }
}

string selectResources()
{
    cout << "\n===== SELECT RESOURCES =====\n"
         << "1. Small (5 Doctors, 8 Rooms)\n"
         << "2. Standard (15 Doctors, 20 Rooms)\n"
         << "3. Large (30 Doctors, 40 Rooms)\n"
         << "Enter choice: ";

    switch (getChoice())
    {
    case 1:
        return "data/resources_small.csv";
    case 2:
        return "data/resources_standard.csv";
    case 3:
        return "data/resources_large.csv";
    default:
        cout << "Invalid resources.\n";
        return "";
    }
}

string selectEventFile(string patientFile)
{
    if (patientFile == "data/patients_10.csv")
        return "data/events_small.csv";

    if (patientFile == "data/patients_100.csv")
        return "data/events_medium.csv";

    if (patientFile == "data/patients_1000.csv")
        return "data/events_large.csv";

    if (patientFile == "data/patients_complex.csv")
        return "data/events_complex.csv";

    return "";
}

int selectOutputMode()
{
    while (true)
    {
        cout << "\n===== SELECT OUTPUT MODE =====\n"
             << "1. Summary Output\n"
             << "2. Detailed Output\n"
             << "Enter choice: ";

        int choice = getChoice();

        if (cin.eof())
            return 0;

        if (choice == 1 || choice == 2)
            return choice;

        cout << "Invalid choice.\n";
    }
}

void displaySimulationHeader(string strategy)
{
    cout << "\n========================================\n"
         << "        NEW SIMULATION STARTED\n"
         << "Strategy: " << strategy << "\n"
         << "========================================\n";
}

void displayRunEnd()
{
    cout << "\n========== SIMULATION ENDED ==========\n";
}

bool runStrategy(PriorityStrategy strategy,
                 string patientFile,
                 string eventFile,
                 string resourceFile)
{
    resetSimulation();
    setPriorityStrategy(strategy);

    if (!loadResourceData(resourceFile))
        return false;

    return runSimulation(patientFile, eventFile);
}

bool runHiddenStrategy(PriorityStrategy strategy,
                       string patientFile,
                       string eventFile,
                       string resourceFile,
                       bool showSummary)
{
    ostringstream output;

    streambuf *original = cout.rdbuf(output.rdbuf());

    bool success = runStrategy(strategy, patientFile,
                               eventFile, resourceFile);

    cout.rdbuf(original);

    if (!success)
    {
        cout << output.str();
    }
    else if (showSummary)
    {
        string result = output.str();

        size_t pos = result.find(
            "========== SIMULATION ANALYTICS");

        if (pos != string::npos)
            cout << result.substr(pos);
        else
            cout << result;
    }

    return success;
}

void runSingleStrategy(PriorityStrategy strategy,
                       string patientFile,
                       string eventFile,
                       string resourceFile)
{
    int mode = selectOutputMode();

    if (mode == 0)
        return;

    if (strategy == SEVERITY_FIRST)
        displaySimulationHeader("Severity First");
    else
        displaySimulationHeader("Dynamic Aging");

    bool success;

    if (mode == 1)
        success = runHiddenStrategy(strategy, patientFile,
                                    eventFile, resourceFile, true);
    else
        success = runStrategy(strategy, patientFile,
                              eventFile, resourceFile);

    if (!success)
        cout << "Simulation failed.\n";

    displayRunEnd();
}

void compareStrategies(string patientFile,
                       string eventFile,
                       string resourceFile)
{
    displaySimulationHeader("Compare Both Strategies");

    SimulationResult first, second;

    bool firstSuccess = runHiddenStrategy(
        SEVERITY_FIRST, patientFile,
        eventFile, resourceFile, false);

    if (firstSuccess)
        first = calculateAnalytics(currentTime);

    bool secondSuccess = runHiddenStrategy(
        DYNAMIC_AGING, patientFile,
        eventFile, resourceFile, false);

    if (secondSuccess)
        second = calculateAnalytics(currentTime);

    if (firstSuccess && secondSuccess)
        displayComparison(first, second);
    else
        cout << "Strategy comparison failed.\n";

    displayRunEnd();
}

void startInteractiveSimulation(string patientFile,
                                string eventFile,
                                string resourceFile)
{
    displaySimulationHeader("Interactive - Dynamic Aging");

    resetSimulation();
    setPriorityStrategy(DYNAMIC_AGING);

    if (loadResourceData(resourceFile))
        runInteractiveSimulation(patientFile, eventFile);
    else
        cout << "Resource loading failed.\n";

    displayRunEnd();
}

int main()
{
    while (true)
    {
        displayMainMenu();

        int choice = getChoice();

        if (choice == 5 || cin.eof())
            break;

        if (choice < 1 || choice > 4)
        {
            cout << "Invalid choice.\n";
            continue;
        }

        string patientFile = selectDataset();

        if (patientFile.empty())
            continue;

        string resourceFile = selectResources();

        if (resourceFile.empty())
            continue;

        string eventFile = selectEventFile(patientFile);

        if (eventFile.empty())
            continue;

        switch (choice)
        {
        case 1:
            runSingleStrategy(SEVERITY_FIRST,
                              patientFile, eventFile, resourceFile);
            break;

        case 2:
            runSingleStrategy(DYNAMIC_AGING,
                              patientFile, eventFile, resourceFile);
            break;

        case 3:
            compareStrategies(patientFile,
                              eventFile, resourceFile);
            break;

        case 4:
            startInteractiveSimulation(patientFile,
                                       eventFile, resourceFile);
            break;
        }
    }

    resetSimulation();

    return 0;
}
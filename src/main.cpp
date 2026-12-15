#include "Models.h"
#include "SimulationEngine.h"
#include "PriorityEngine.h"
#include "DataLoader.h"

// ==========================================
// OUTPUT FUNCTIONS
// ==========================================

void displayMainMenu()
{
    cout << "\n========================================\n";
    cout << "    SMART HOSPITAL EMERGENCY SYSTEM\n";
    cout << "========================================\n";

    cout << "1. Run Severity First Strategy\n";
    cout << "2. Run Dynamic Aging Strategy\n";
    cout << "3. Compare Both Strategies\n";
    cout << "4. Exit\n";

    cout << "\nEnter your choice: ";
}

void displayDatasetMenu()
{
    cout << "\n========== SELECT DATASET ==========\n";

    cout << "1. Small Dataset (10 Patients)\n";
    cout << "2. Medium Dataset (100 Patients)\n";
    cout << "3. Large Dataset (1000 Patients)\n";
    cout << "4. Complex Scenario\n";

    cout << "\nEnter your choice: ";
}

void displayResourceMenu()
{
    cout << "\n========== SELECT RESOURCES ==========\n";

    cout << "1. Small (5 Doctors, 8 Rooms)\n";
    cout << "2. Standard (15 Doctors, 20 Rooms)\n";
    cout << "3. Large (30 Doctors, 40 Rooms)\n";

    cout << "\nEnter your choice: ";
}

// ==========================================
// DATASET SELECTION
// ==========================================

string selectDataset()
{
    int choice;

    displayDatasetMenu();

    cin >> choice;

    switch (choice)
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
        cout << "Invalid dataset choice.\n";
        return "";
    }
}

// ==========================================
// RESOURCE SELECTION
// ==========================================

string selectResources()
{
    int choice;

    displayResourceMenu();

    cin >> choice;

    switch (choice)
    {
    case 1:
        return "data/resources_small.csv";

    case 2:
        return "data/resources_standard.csv";

    case 3:
        return "data/resources_large.csv";

    default:
        cout << "Invalid resource choice.\n";
        return "";
    }
}

// ==========================================
// RUN SELECTED STRATEGY
// ==========================================

void runStrategy(PriorityStrategy strategy,
                 string patientFile,
                 string eventFile,
                 string resourceFile)
{
    resetSimulation();

    setPriorityStrategy(strategy);

    if (!loadResourceData(resourceFile))
    {
        cout << "Unable to load resources.\n";
        return;
    }

    if (strategy == SEVERITY_FIRST)
        cout << "\nRunning Severity First Strategy\n";

    else
        cout << "\nRunning Dynamic Aging Strategy\n";

    runSimulation(patientFile, eventFile);
}

// ==========================================
// STRATEGY COMPARISON
// ==========================================

void compareStrategies(string patientFile,
                       string eventFile,
                       string resourceFile)
{
    cout << "\n========== STRATEGY COMPARISON ==========\n";

    runStrategy(SEVERITY_FIRST,
                patientFile,
                eventFile,
                resourceFile);

    runStrategy(DYNAMIC_AGING,
                patientFile,
                eventFile,
                resourceFile);
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main()
{
    int choice;

    while (true)
    {
        displayMainMenu();

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            break;
        }

        if (choice == 4)
        {
            cout << "\nExiting Hospital System...\n";
            break;
        }

        if (choice < 1 || choice > 4)
        {
            cout << "Invalid choice.\n";
            continue;
        }

        string patientFile = selectDataset();

        if (patientFile.empty())
        {
            if (cin.fail())
                break;

            continue;
        }

        string resourceFile = selectResources();

        if (resourceFile.empty())
        {
            if (cin.fail())
                break;

            continue;
        }

        string eventFile = "data/events_standard.csv";

        if (patientFile == "data/patients_complex.csv")
        {
            eventFile = "data/events_complex.csv";
        }

        switch (choice)
        {
        case 1:
            runStrategy(SEVERITY_FIRST,
                        patientFile,
                        eventFile,
                        resourceFile);
            break;

        case 2:
            runStrategy(DYNAMIC_AGING,
                        patientFile,
                        eventFile,
                        resourceFile);
            break;

        case 3:
            compareStrategies(patientFile,
                              eventFile,
                              resourceFile);
            break;
        }
    }

    resetSimulation();

    return 0;
}
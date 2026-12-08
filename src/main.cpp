cd "C:\Users\User\Desktop\Smart Hospital Emergency System\SmartHospitalEmergencySystem"
Get-ChildItem -Force#include "../include/PatientManager.h"

int main()
{
    insertPatient(1, "Ali", 0, 1, "Cardiology");
    insertPatient(2, "Ahmed", 5, 3, "General");

    displayPatients();

    return 0;
}
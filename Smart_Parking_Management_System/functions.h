#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX_SLOTS 50

//Parking Slots Status
int Parking_Slots[MAX_SLOTS] = {0};
int Count_Vehicles = 0;

//Struct for Vehicle information
typedef struct
{
    int ID;
    int Slot_Number;
    int Parking_Status;
    string color;
    string Owner_Name;
    string Plate_Number;
    string Vehicle_Type;
    
    time_t Entry_Time = time(NULL);
}Vehicle_Name;

Vehicle_Name Vehicles[MAX_SLOTS];

//Function Prototypes
void edit_vehicle(int id);
void remove_vehicle(int id);
void assign_slot(int id);
float calculate_fees(int id);



#endif

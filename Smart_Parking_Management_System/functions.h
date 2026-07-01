#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <time.h>
#include <stdio.h>

//Max Variables Limit
#define MAX_SLOTS 50
#define MAX_INPUT_SIZE 30
#define MAX_ID_NUMBER 1000

//Parking Slots Status
int Parking_Slots[MAX_SLOTS];
int Count_Vehicles;
int Vehicle_Number;

FILE *Data_File;

//Struct for Vehicle information
typedef struct
{
    int ID;
    int Slot_Number;
    int Parking_Status;
    char Owner_Name[MAX_INPUT_SIZE];
    char Plate_Number[MAX_INPUT_SIZE];
    char Vehicle_Type[MAX_INPUT_SIZE];
    char Vehicle_Color[MAX_INPUT_SIZE];
    
    time_t Entry_Time;
}Vehicle_Data;

Vehicle_Data Vehicles[MAX_SLOTS];

//Function Prototypes
void save_data();
void load_data();
void add_vehicle();
void Print_Vehicle_Data();
void edit_vehicle();
void remove_vehicle();
void assign_slot();
float calculate_fees();






































void display_parking_overview();
void search_about_vehicle ();

#endif






















































































#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <time.h>
#include <stdio.h>

//Max Variables Limit
#define MAX_SLOTS 50
#define MAX_VEHICLES 200
#define MAX_INPUT_SIZE 30
#define MAX_ID_NUMBER 1000
#define FIXED_FEE 100
#define EXTRA_CHARGE 200

//Parking Slots Status
int Parking_Slots[MAX_SLOTS];
int Count_Vehicles;
int Count_Vehicles_Parked;

FILE *Data_File;

//Struct for Vehicle information
typedef struct
{
    int ID;
    int Slot_Number;
    int Parking_Status;
    char Owner_Name[MAX_INPUT_SIZE];
    char Plate_Number[MAX_INPUT_SIZE];
    char Vehicle_Type[MAX_INPUT_SIZE];
    char Vehicle_Color[MAX_INPUT_SIZE];
    
    time_t Entry_Time;
}Vehicle_Data;

Vehicle_Data Vehicles[MAX_VEHICLES];

//Function Prototypes
void save_data();
void load_data();
void remove_vehicle();
void assign_slot();


void add_vehicle();
void Print_Vehicle_Data();
void edit_vehicle();
void calculate_fees();
void release_slot();






































void display_parking_overview();
void search_about_vehicle ();

#endif
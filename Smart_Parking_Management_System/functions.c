#include "./functions.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

//Saves all current parking records into a text file for data persistence.
void save_data()
{
    Data_File = fopen("data_file.txt" , "w");

    fprintf(Data_File , "%d\n" , Count_Vehicles);
    fprintf(Data_File , "%d\n" , Count_Vehicles_Parked);

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID)
        {
            fprintf(Data_File , "%d\n" , Vehicles[i].ID);
            fprintf(Data_File , "%d\n" , Vehicles[i].Slot_Number);
            fprintf(Data_File , "%d\n" , Vehicles[i].Parking_Status);
            fprintf(Data_File , "%s" , Vehicles[i].Owner_Name);
            fprintf(Data_File , "%s" , Vehicles[i].Plate_Number);
            fprintf(Data_File , "%s" , Vehicles[i].Vehicle_Type);
            fprintf(Data_File , "%s" , Vehicles[i].Vehicle_Color);
            fprintf(Data_File , "%lld\n" , Vehicles[i].Entry_Time);
        }
    }

    fclose(Data_File);
}

//Loads existing parking records from the text file into the system memory.
void load_data()
{
    char buffer[MAX_INPUT_SIZE];
    Data_File = fopen("data_file.txt" , "r");

    if (Data_File == NULL) 
    {
        return;
    }

    if(fgets(buffer , sizeof(buffer) , Data_File))
        Count_Vehicles = atoi(buffer);

    if(fgets(buffer , sizeof(buffer) , Data_File))
        Count_Vehicles_Parked = atoi(buffer);

    for(int i = 0 ; i < Count_Vehicles ; i++)
    {
        if(fgets(buffer , sizeof(buffer) , Data_File))
            Vehicles[i].ID = atoi(buffer);

        if(fgets(buffer , sizeof(buffer) , Data_File))
            Vehicles[i].Slot_Number = atoi(buffer);

        if(fgets(buffer , sizeof(buffer) , Data_File))
            Vehicles[i].Parking_Status = atoi(buffer);

        fgets(Vehicles[i].Owner_Name , MAX_INPUT_SIZE , Data_File);
        fgets(Vehicles[i].Plate_Number , MAX_INPUT_SIZE , Data_File);
        fgets(Vehicles[i].Vehicle_Type , MAX_INPUT_SIZE , Data_File);
        fgets(Vehicles[i].Vehicle_Color , MAX_INPUT_SIZE , Data_File);

        if(fgets(buffer , sizeof(buffer) , Data_File))
            Vehicles[i].Entry_Time = atoll(buffer);
    }

    fclose(Data_File);
}

//Finds an available parking slot and assigns it to a specific vehicle.
void assign_slot()
{
    int id;
    int vehicle_slot;
    int vehicle_place;
    int found_id = 0;
    char buffer[MAX_INPUT_SIZE];

    if(Count_Vehicles_Parked >= MAX_SLOTS)
    {
        printf("Sorry!!\nOur Parking is Full.\n");
        return;
    }

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID == id)
        {
            vehicle_place = i;
            found_id = 1;
            break;
        }
    }

    if(!found_id)
    {
        printf("Your Car is not existed.\n");
        return;
    }

    if(Vehicles[vehicle_place].Parking_Status)
    {
        printf("Your Car is already Parked.\n");
        return;
    }

    printf("\n======================Available Slots====================\n");
    for(int i = 0 ; i < MAX_SLOTS ; i++)
    {
        if(Parking_Slots[i] == 0)
        {
            printf("%d ", i + 1);
        }

        if(i % 15 == 0 && i)
        {
            printf("\n");
        }
    }
    printf("\n_________________________________________________________\n");
    printf("Choose the place : ");

    fgets(buffer , sizeof(buffer) , stdin);
    vehicle_slot = atoi(buffer);

    if(vehicle_slot > MAX_SLOTS)
    {
        printf("The slot number %d is not exised.\n" , vehicle_slot);
        return;
    }

    if(Parking_Slots[vehicle_slot - 1] == 1)
    {
        printf("Sorry!!\nThis Place is not available.\n");
        return;
    }

    Parking_Slots[vehicle_slot - 1] = 1;
    Vehicles[vehicle_place].Parking_Status = 1;
    Vehicles[vehicle_place].Slot_Number = vehicle_slot;
    Vehicles[vehicle_place].Entry_Time = time(NULL);

    Count_Vehicles_Parked++;

    save_data();
    printf("Vehicle Parked successfully!\n");
}

//Releases a specific parking slot and marks it as available.
void release_slot()
{
    char buffer[MAX_INPUT_SIZE];
    int id;

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    if(id < 1 || id > MAX_ID_NUMBER)
    {
        printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
        return;
    }

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID == id)
        {
            if(!Vehicles[i].Parking_Status)
            {
                printf("Your Vehicle is not Parked.\n");
                return;
            }

            Vehicles[i].Parking_Status = 0;
            Parking_Slots[Vehicles[i].Slot_Number - 1] = 0;
            Vehicles[i].Slot_Number = 0;

            Count_Vehicles_Parked--;

            save_data();
            printf("Vehicle Released successfully!\n");
            return;
        }
    }

    printf("Your Car is not exised.\n");
}

//Adds a new vehicle to the parking system and stores its data.
void add_vehicle()
{
    int id;
    int vehicle_place = -1;
    char buffer[MAX_INPUT_SIZE];

    if(Count_Vehicles >= MAX_VEHICLES)
    {
        printf("Sorry!!\nOur System is Full.\n");
        return;
    }

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    if(id < 1 || id > MAX_ID_NUMBER)
    {
        printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
        return;
    }

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID == id)
        {
            printf("Your Car is already there.");
            return;
        }
        if (Vehicles[i].ID == 0 && vehicle_place == -1) 
        {
            vehicle_place = i;
        }
    }

    Vehicles[vehicle_place].ID = id;

    printf("Enter Your Name : ");
    fgets(Vehicles[vehicle_place].Owner_Name , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Plate_Number : ");
    fgets(Vehicles[vehicle_place].Plate_Number , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Vehicle_Type : ");
    fgets(Vehicles[vehicle_place].Vehicle_Type , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Vehicle_Color : ");
    fgets(Vehicles[vehicle_place].Vehicle_Color , MAX_INPUT_SIZE , stdin);

    Vehicles[vehicle_place].Slot_Number = 0;
    Vehicles[vehicle_place].Parking_Status = 0;
    Vehicles[vehicle_place].Entry_Time = 0;

    Count_Vehicles++;

    save_data();
    printf("Vehicle added successfully!\n");
}

//Searches for a vehicle and displays its full information and current status.
void Print_Vehicle_Data()
{
    int id;
    int vehicle_place = -1;
    char buffer[MAX_INPUT_SIZE];
    char string_entry_time[MAX_INPUT_SIZE];

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    if(id < 1 || id > MAX_ID_NUMBER)
    {
        printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
        return;
    }

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID == id)
        {
            vehicle_place = i;
            break;
        }
    }

    if(vehicle_place == -1)
    {
        printf("Your car is not in the Parking!!");
        return;
    }

    printf("\n=====Vehicle Details========\n");
    printf("Owner Name    : %s" , Vehicles[vehicle_place].Owner_Name);
    printf("ID            : %d\n" , Vehicles[vehicle_place].ID);
    printf("Plate Number  : %s" , Vehicles[vehicle_place].Plate_Number);
    printf("Vehicle Type  : %s" , Vehicles[vehicle_place].Vehicle_Type);
    printf("Vehicle Color : %s" , Vehicles[vehicle_place].Vehicle_Color);

    if(Vehicles[vehicle_place].Parking_Status)
    {
        printf("Slot Number   : %d\n" , Vehicles[vehicle_place].Slot_Number);
        printf("The Car is parked.\n");

        struct tm *struct_entry_time = localtime(&Vehicles[vehicle_place].Entry_Time);
        strftime(string_entry_time , sizeof(string_entry_time) , "%I:%M:%S %p" , struct_entry_time);
        printf("Entry Time    : %s\n" , string_entry_time);
    }
    else
    {
        printf("The Car is not parked.\n");
    }

    printf("________________________________________\n");
}

//Edits the details of an existing vehicle based on its unique ID.
void edit_vehicle() 
{
    int old_id;
    int new_id;
    char buffer[MAX_INPUT_SIZE];

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    old_id = atoi(buffer);

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID == old_id)
        {
            printf("Enter New ID : ");
            fgets(buffer , sizeof(buffer) , stdin);
            new_id= atoi(buffer);

            if(new_id < 1 || new_id > MAX_ID_NUMBER)
            {
                printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
                return;
            }

            Vehicles[i].ID = new_id;

            printf("Enter New Owner_Name: ");
            fgets(Vehicles[i].Owner_Name , MAX_INPUT_SIZE , stdin);

            printf("Enter New Plate_Number : ");
            fgets(Vehicles[i].Plate_Number , MAX_INPUT_SIZE , stdin);

            printf("Enter New Vehicle_Type : ");
            fgets(Vehicles[i].Vehicle_Type , MAX_INPUT_SIZE , stdin);

            printf("Enter New Vehicle_Color : ");
            fgets(Vehicles[i].Vehicle_Color , MAX_INPUT_SIZE , stdin);

            save_data();
            printf("Data updated successfully!\n");
            return;
        }
    }

    printf("Vehicle with ID %d not found.\n", old_id);
}

//Removes a vehicle record from the system and frees up its assigned slot.
void remove_vehicle() 
{
    int id;
    char buffer[MAX_INPUT_SIZE];

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    if(id < 1 || id > MAX_ID_NUMBER)
    {
        printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
        return;
    }

    for (int i = 0 ; i < MAX_VEHICLES ; i++) 
    {
        if (Vehicles[i].ID == id) 
        {
            Vehicles[i].ID = 0;
            strcpy(Vehicles[i].Plate_Number , "0");
            strcpy(Vehicles[i].Vehicle_Type , "0");
            strcpy(Vehicles[i].Owner_Name , "0");
            strcpy(Vehicles[i].Vehicle_Color , "0");

            if(Vehicles[i].Parking_Status)
            {
                Vehicles[i].Parking_Status = 0;
                Parking_Slots[Vehicles[i].Slot_Number - 1] = 0;

                Count_Vehicles_Parked--;
                Vehicles[i].Slot_Number = 0;
            }

            Count_Vehicles--;

            save_data();
            printf("Vehicle removed successfully!\n");
            return;
        }
    }

    printf("Vehicle with ID %d not found.\n", id);
}

//Calculates the total parking fees based on the duration of stay.
void calculate_fees() 
{
    int id;
    double fee = 0;
    double duaration = 0;
    double total_hours = 0;
    char buffer[MAX_INPUT_SIZE];

    time_t end_time = time(NULL);

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    if(id < 1 || id > MAX_ID_NUMBER)
    {
        printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
        return;
    }

    for (int i = 0 ; i < MAX_VEHICLES ; i++) 
    {
        if (Vehicles[i].ID == id) 
        {
            if(!Vehicles[i].Parking_Status)
            {
                printf("Your Vehicle is not Parking!!\n");
                return;
            }

            duaration = difftime(end_time , Vehicles[i].Entry_Time);

            if(duaration <= 3600.00)
            {
                fee = FIXED_FEE;
            }
            else
            {
                total_hours = ceil(duaration / 3600.00) - 1;
                fee = FIXED_FEE + (total_hours * EXTRA_CHARGE);
            }

            printf("Total fees for vehicle %d is: %.2f EGP\n", id , fee);
            return;
        }
    }

    printf("Your Vehicle is not found!\n");
}

//Displays an overview of the parking system status.
void display_parking_overview() 
{
    printf("\n=== Parking Overview ===\n");
    printf("Total slots          : %d\n", MAX_SLOTS);
    printf("Occupied slots       : %d\n", Count_Vehicles_Parked);
    printf("Available slots      : %d\n", MAX_SLOTS - Count_Vehicles_Parked);
    printf("Occupancy percentage : %.2f%%\n", ((float)Count_Vehicles_Parked / MAX_SLOTS) * 100);
    printf("________________________________________\n");
}

//Searches for a vehicle in the system using different methods.
void search_about_vehicle() 
{
    int id;
    int method_number;
    char plate_number[MAX_INPUT_SIZE];
    char owner_name[MAX_INPUT_SIZE];
    char buffer[MAX_INPUT_SIZE];

    printf("\n\tVehicle Search System\n");
    printf("_____________________________________\n");
    printf("1. Search Using Id.\n");
    printf("2. Search Using Plate Number.\n");
    printf("3. Search Using Owner Name.\n");

    printf("\nEnter The Number of Search Method : ");
    fgets(buffer , sizeof(buffer) , stdin);
    method_number = atoi(buffer);

    switch(method_number)
    {
        case 1 :
        {
            printf("Enter Your ID : ");
            fgets(buffer , sizeof(buffer) , stdin);
            id = atoi(buffer);

            if(id < 1 || id > MAX_ID_NUMBER)
            {
                printf("Invalid ID!!\nID shouldn't be more than %d\n" , MAX_ID_NUMBER);
                return;
            }

            for(int i = 0 ; i < MAX_VEHICLES ; i++)
            {
                if(Vehicles[i].ID == id)
                {
                    printf("Vehicle found in the System.\n");
                    return;
                }
            }
            
            printf("Vehicle not found in the System.\n");
            break;
        }
        case 2 :
        {
            printf("Enter Your Plate Number : ");
            fgets(plate_number , sizeof(plate_number) , stdin);

            for(int i = 0 ; i < MAX_VEHICLES ; i++)
            {
                if(Vehicles[i].ID != 0 && strcmp(Vehicles[i].Plate_Number, plate_number) == 0)
                {
                    printf("Vehicle found in the System.\n");
                    return;
                }
            }
            
            printf("Vehicle not found in the System.\n");
            break;
        }
        case 3 :
        {
            printf("Enter Your Name : ");
            fgets(owner_name , sizeof(owner_name) , stdin);

            for(int i = 0 ; i < MAX_VEHICLES ; i++)
            {
                if(Vehicles[i].ID != 0 && strcmp(Vehicles[i].Owner_Name , owner_name) == 0)
                {
                    printf("Vehicle found in the System.\n");
                    return;
                }
            }
            
            printf("Vehicle not found in the System.\n");
            break;            
        }
        default : 
        {
            printf("Invalid Input!!\nWe have only 3 Search Methods\n");
            break;
        }
    }
}
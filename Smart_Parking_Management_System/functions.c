#include "./functions.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

//Saves all current parking records into a text file for data persistence.
void save_data()
{
    Data_File = fopen("data_file.txt" , "w");

    fprintf(Data_File , "%d\n" , Count_Vehicles);
    for(int i = 0 ; i < Count_Vehicles ; i++)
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

    fclose(Data_File);
}

//Loads existing parking records from the text file into the system memory.
void load_data()
{
    char buffer[MAX_INPUT_SIZE];
    Data_File = fopen("data_file.txt" , "r");

    if(fgets(buffer , sizeof(buffer) , Data_File))
        Count_Vehicles = atoi(buffer);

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

//Adds a new vehicle to the parking system and stores its data.
void add_vehicle()
{
    char buffer[MAX_INPUT_SIZE];
    int id;

    if(Count_Vehicles < MAX_SLOTS)
    {
        Vehicle_Number = Count_Vehicles;
        
    }
    else
    {
        int found_place = 0;
        for(int i = 0 ; i < MAX_SLOTS ; i++)
        {
            if(Parking_Slots[i] == 0)
            {
                Vehicle_Number = i;
                found_place = 1;
            }
        }

        if(!found_place)
        {
            printf("Sorry!!\nOur Parking is Full.");
            return;
        }
    }

    printf("Enter Your ID : ");
    id = atoi(fgets(buffer , sizeof(buffer) , stdin));

    if(id < 0 || id > MAX_ID_NUMBER)
    {
        printf("Invalid ID!!\nID shouldn't be more than %d" , MAX_ID_NUMBER);
        return;
    }
    else
    {
        for(int i = 0 ; i < Count_Vehicles ; i++)
        {
            if(Vehicles[i].ID == id)
            {
                printf("Your Car is already there.");
                return;
            }
        }

        Vehicles[Count_Vehicles].ID = id;
    }

    printf("Enter Your Name : ");
    fgets(Vehicles[Vehicle_Number].Owner_Name , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Plate_Number : ");
    fgets(Vehicles[Vehicle_Number].Plate_Number , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Vehicle_Type : ");
    fgets(Vehicles[Vehicle_Number].Vehicle_Type , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Vehicle_Color : ");
    fgets(Vehicles[Vehicle_Number].Vehicle_Color , MAX_INPUT_SIZE , stdin);

    Vehicles[Vehicle_Number].Parking_Status = 1;
    Vehicles[Vehicle_Number].Slot_Number = Vehicle_Number + 1;
    Vehicles[Vehicle_Number].Entry_Time = time(NULL);

    Parking_Slots[Vehicle_Number] = 1;
    Count_Vehicles++;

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
    id = atoi(fgets(buffer , sizeof(buffer) , stdin));

    for(int i = 0 ; i < Count_Vehicles ; i++)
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
    printf("Slot Number   : %d\n" , Vehicles[vehicle_place].Slot_Number);

    if(Vehicles[vehicle_place].Parking_Status)
    {
        printf("The Car is parked.\n");
    }
    else
    {
        printf("The Car is not parked.\n");
        printf("________________________________________\n");
        return;
    }

    struct tm *struct_entry_time = localtime(&Vehicles[vehicle_place].Entry_Time);
    strftime(string_entry_time , sizeof(string_entry_time) , "%I:%M:%S %p" , struct_entry_time);
    printf("Entry Time    : %s\n" , string_entry_time);
    printf("________________________________________\n");
}

void edit_vehicle() 
{
    printf("Enter the ID of the vehicle to edit: ");
    int id_to_edit;
    scanf("%d", &id_to_edit);

    for (int i = 0; i < MAX_SLOTS; i++) 
    {
        if (Vehicles[i].ID == id_to_edit) 
        {
        printf("Enter new owner name: ");
        scanf("%s", Vehicles[i].Owner_Name);
        printf("Data updated successfully!\n");
        return;
        }
    }

    printf("Vehicle with ID %d not found.\n", id_to_edit);
}























/*
void edit_vehicle(int id) 
{
  for (int i = 0; i < MAX_SLOTS; i++) 
  {
    if (Vehicles[i].ID == id) {

      printf("Enter new owner name: ");
      scanf("%s", Vehicles[i].Owner_Name);
      printf("Data updated successfully!\n");
      return;
    }
  }
  printf("Vehicle with ID %d not found.\n", id);
}

void remove_vehicle(int id) {
  for (int i = 0; i < MAX_SLOTS; i++) {
    if (Vehicles[i].ID == id) {
      Vehicles[i].ID = 0;
      Vehicles[i].Owner_Name[0] = '\0';
      printf("Vehicle removed successfully!\n");
      return;
    }
  }
  printf("Vehicle with ID %d not found.\n", id);
}

void assign_slot(int id, char name[]) {
  for (int i = 0; i < MAX_SLOTS; i++) {
    if (Vehicles[i].ID == 0) {
      Vehicles[i].ID = id;
      strcpy(Vehicles[i].Owner_Name, name);
      printf("Vehicle assigned to slot %d successfully!\n", i);
      return;
    }
  }
  printf("Sorry, no empty slots available!\n");
}

void calculate_fees(int id) {
  for (int i = 0; i < MAX_SLOTS; i++) {
    if (Vehicles[i].ID == id) {
      int hours = 5;
      int rate = 10;
      int total = hours * rate;
      printf("Total fees for vehicle %d is: %d EGP\n", id, total);
      return;
    }
  }
  printf("Vehicle not found!\n");
}




//Displays an overview of the parking lot, including total slots, occupied slots, available slots, and occupancy percentage.
void display_parking_overview() {
    int occupied_count = 0;
    int total_slots = MAX_SLOTS; 

    for (int i = 0; i < Count_Vehicles; i++) {
        if (Vehicles[i].Parking_Status == 1) {
            occupied_count++;
        }
    }

    printf("\n=== Parking Overview ===\n");
    printf("Total slots: %d\n", total_slots);
    printf("Occupied slots: %d\n", occupied_count);
    printf("Available slots: %d\n", total_slots - occupied_count);
    printf("Occupancy percentage: %.2f%%\n", ((float)occupied_count / total_slots) * 100);
    printf("========================\n");
}




//Searches about vehicle .
void search_about_vehicle() {
    char search_input[50];
    int found = 0;

    printf("Enter Vehicle ID or Plate Number to search: ");
    fgets(search_input, sizeof(search_input), stdin);
    search_input[strcspn(search_input, "\n")] = 0;

    for (int i = 0; i < Count_Vehicles ; i++) {
        if (atoi(search_input) == Vehicles[i].Id || strcmp(search_input, vehicles[i].plate_number) == 0) {
            printf("Vehicle Found!\n");
            print_Vehicle_Data(Vehicles[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Vehicle not found.\n");
    }
}


*/


















































































































































































































//Displays an overview of the parking lot, including total slots, occupied slots, available slots, and occupancy percentage.
void display_parking_overview() {
    int occupied_count = 0;
    int total_slots = MAX_SLOTS; 

    for (int i = 0; i < Count_Vehicles; i++) {
        if (Vehicles[i].Parking_Status == 1) {
            occupied_count++;
        }
    }

    printf("\n=== Parking Overview ===\n");
    printf("Total slots: %d\n", total_slots);
    printf("Occupied slots: %d\n", occupied_count);
    printf("Available slots: %d\n", total_slots - occupied_count);
    printf("Occupancy percentage: %.2f%%\n", ((float)occupied_count / total_slots) * 100);
    printf("========================\n");
}




//Searches about vehicle .
void search_about_vehicle() {
    char search_input[50];
    int found = 0;

    printf("Enter Vehicle ID or Plate Number to search: ");
    fgets(search_input, sizeof(search_input), stdin);
    search_input[strcspn(search_input, "\n")] = 0;

    for (int i = 0; i < Count_Vehicles ; i++) {
        if (atoi(search_input) == Vehicles[i].Id || strcmp(search_input, vehicles[i].plate_number) == 0) {
            printf("Vehicle Found!\n");
            print_Vehicle_Data(Vehicles[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Vehicle not found.\n");
    }
}

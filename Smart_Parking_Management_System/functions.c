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
    int available_slot;
    char buffer[MAX_INPUT_SIZE];

    printf("Enter Your ID : ");
    fgets(buffer , sizeof(buffer) , stdin);
    id = atoi(buffer);

    if(Count_Vehicles_Parked >= MAX_SLOTS)
    {
        printf("Sorry!!\nOur Parking is Full.\n");
        return;
    }

    for(int i = 0 ; i < MAX_SLOTS ; i++)
    {
        if(Parking_Slots[i] == 0)
        {
            Parking_Slots[i] = 1;
            available_slot = i + 1;
            break;
        }
    }

    for(int i = 0 ; i < MAX_VEHICLES ; i++)
    {
        if(Vehicles[i].ID == id)
        {
            Vehicles[i].Parking_Status = 1;
            Vehicles[i].Slot_Number = available_slot;
            Vehicles[i].Entry_Time = time(NULL);

            Count_Vehicles_Parked++;

            printf("Vehicle Parked successfully!\n");
            return;
        }
    }

    printf("Your Car is not existed.\n");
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

            printf("Vehicle Released successfully!\n");
            return;
        }
    }

    printf("Your Car is not exised.\n");
}

//Adds a new vehicle to the parking system and stores its data.
void add_vehicle()
{
    char buffer[MAX_INPUT_SIZE];
    int id;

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
    }

    Vehicles[Count_Vehicles].ID = id;

    printf("Enter Your Name : ");
    fgets(Vehicles[Count_Vehicles].Owner_Name , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Plate_Number : ");
    fgets(Vehicles[Count_Vehicles].Plate_Number , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Vehicle_Type : ");
    fgets(Vehicles[Count_Vehicles].Vehicle_Type , MAX_INPUT_SIZE , stdin);

    printf("Enter Your Vehicle_Color : ");
    fgets(Vehicles[Count_Vehicles].Vehicle_Color , MAX_INPUT_SIZE , stdin);

    Vehicles[Count_Vehicles].Slot_Number = 0;
    Vehicles[Count_Vehicles].Parking_Status = 0;
    Vehicles[Count_Vehicles].Entry_Time = 0;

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
            strcpy(Vehicles[i].Plate_Number , "\0");
            strcpy(Vehicles[i].Vehicle_Type , "\0");
            strcpy(Vehicles[i].Owner_Name , "\0");
            strcpy(Vehicles[i].Vehicle_Color , "\0");

            if(Vehicles[i].Parking_Status)
            {
                Vehicles[i].Parking_Status = 0;
                Parking_Slots[Vehicles[i].Slot_Number - 1] = 0;

                Count_Vehicles_Parked--;
                Vehicles[i].Slot_Number = 0;
            }

            Count_Vehicles--;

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
*/

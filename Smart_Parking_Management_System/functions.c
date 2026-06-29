#include <string.h>
#include "functions.h"

void edit_vehicle(int id) {  
    for(int i=0; i< MAX_SLOTS; i++)  {
        if (Vehicles[i].ID==id) {

            printf("Enter new owner name: "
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
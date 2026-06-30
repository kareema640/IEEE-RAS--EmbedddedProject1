#include "./functions.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

int main() 
{
    char buffer[MAX_INPUT_SIZE];
    int op = 0;

    memset(Parking_Slots, 0, sizeof(Parking_Slots));
    Count_Vehicles = 0;
    Vehicle_Number = 0;

    time_t now = time(NULL);
    char *date = ctime(&now);

    load_data();

    //=======User Interface=======
    printf("\n%s" , date);
    printf("\n=========== WELCOME SMART PARKING MANAGEMENT SYSTEM ===========\n\n");
    printf("\t\t  The Operations\n");
    printf("\t_________________________________________\n\n");
    printf("\t\t-------------------------------\n");
    printf("\t\t| 1. Add_Vehicle              |\n");
    printf("\t\t| 2. Edit_Vehicle             |\n");
    printf("\t\t| 3. Print_Vehicle_Data       |\n");
    printf("\t\t| 4. Remove_Vehicle           |\n");
    printf("\t\t| 5. Display_Parking_Overview |\n");
    printf("\t\t| 6. Search_about_vehicle     |\n");
    printf("\t\t| 7. Calculate_Fees           |\n");
    printf("\t\t-------------------------------\n");

    while(1) 
    {
        printf("\nChoose the Operation : ");
        fgets(buffer , sizeof(buffer) , stdin);
        op = atoi(buffer);

        if(op < 1 || op > 7)
        {
            printf("\nInvalid Inputs!!\nWe have only 7 Operations!!\n");
            save_data();
            return 0;
        }

        switch(op)
        {
            case 1 :
                add_vehicle();
                break;
            case 2 :
                edit_vehicle();
                break;
            case 3 :
                Print_Vehicle_Data();
                break;





   
     }

    }

    save_data();
    return 0;
}


/*
switch(op) 
      {
      case 2:
        printf("Enter the ID of the vehicle to edit: ");
        int id_to_edit;
        scanf("%d", &id_to_edit);
        edit_vehicle(id_to_edit);
        break;

      case 4:
        printf("Enter the ID of the vehicle to remove: ");
        int id_to_remove;
        scanf("%d", &id_to_remove);
        remove_vehicle(id_to_remove);
        break;

      case 5: 
      {
        int id;
        char name[50];
        printf("Enter Vehicle ID: ");
        scanf("%d", &id);
        printf("Enter Owner Name: ");
        scanf("%s", name);
        assign_slot(id, name);
        break;

      case 7:
        printf("Enter Vehicle ID to calculate fees: ");
        int id_fees;
        scanf("%d", &id_fees);
        calculate_fees(id_fees);
        break;

          case 5 :  
                 display_Parking_overview();
                 break; 
            case 6 :  
                 Search_about_vehicle();
                 break;    
      }
      }
    */
#include "./functions.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

int main() 
{
    char buffer[MAX_INPUT_SIZE];
    int op = 0;

    Count_Vehicles = 0;
    Count_Vehicles_Parked = 0;
    memset(Parking_Slots, 0, sizeof(Parking_Slots));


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
    printf("\t\t| 2. Assign_Slot              |\n");
    printf("\t\t| 3. Release_Slot             |\n");
    printf("\t\t| 4. Edit_Vehicle             |\n");
    printf("\t\t| 5. Print_Vehicle_Data       |\n");
    printf("\t\t| 6. Remove_Vehicle           |\n");
    printf("\t\t| 7. Display_Parking_Overview |\n");
    printf("\t\t| 8. Search_about_Vehicle     |\n");
    printf("\t\t| 9. Calculate_Fees           |\n");
    printf("\t\t-------------------------------\n");

    while(1) 
    {
        printf("\nChoose the Operation : ");
        fgets(buffer , sizeof(buffer) , stdin);
        op = atoi(buffer);

        switch(op)
        {
            case 1 :
                add_vehicle();
                break;
            case 2 :
                assign_slot();
                break;
            case 3 :
                release_slot();
                break;
            case 4 :
                edit_vehicle();
                break;
            case 5 :
                Print_Vehicle_Data();
                break;
            case 6 :
                remove_vehicle();
                break;
            case 7 :
                display_parking_overview();
                break;
            case 8 :
                search_about_vehicle ();
                break;
            case 9 :
                calculate_fees();
                break;
            default : 
            {
                printf("\nInvalid Inputs!!\nWe have only 9 Operations!!\n");
                save_data();
                return 0;
            }
        }

    }

    save_data();
    return 0;
}
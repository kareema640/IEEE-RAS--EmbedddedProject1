#include <stdio.h>
#include <time.h>
#include "./functions.h"

int main()
{
    int op;
    While(1) {
    
    //=======User Interface=======
    printf("=========== WELCOME SMART PARKING MANAGEMENT SYSTEM ===========\n\n");
    printf("The Operations : \n");
    printf("1. Add_Vehicle\n
            2. Edit_Vehicle\n
            3. Print_Vehicle_Data\n
            4. Remove_Vehicle\n
            5. Assign_Slot\n
            6. Release_Slot\n
            7. Calculate_Fees\n");
    
    printf("Choose the Operation : ");

    scanf("%d" , &op);
    switch(op) {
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

        case 5: {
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
}
    }
}
return 0;
}
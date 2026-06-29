#include <stdio.h>
#include <time.h>
#include "./functions.h"

int main()
{
    int op;
    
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
}
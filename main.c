
#include <stdio.h>
#include "common.h"

int main()
{
    int choice;

    do
    {
        printf("\n");
        printf("========================================\n");
        printf("       INSTITUTION LOST AND FOUND\n");
        printf("========================================\n");

        printf("\n1. Admin Login");
        printf("\n2. User Registration");
        printf("\n3. User Login");
        printf("\n4. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                adminLogin();
                break;

            case 2:
                registerUser();
                break;

            case 3:
                loginUser();
                break;

            case 4:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 4);

    return 0;
}


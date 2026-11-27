
#include <stdio.h>
#include "lifelink.h"

int main()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("              LIFELINK\n");
        printf(" BLOOD DONOR & EMERGENCY SYSTEM\n");
        printf("====================================\n");

        printf("\n1. Register as a Donor");
        printf("\n2. Search for a Donor");
        printf("\n3. Submit Blood Request");
        printf("\n4. Admin Panel");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                registerDonor();
                break;

            case 2:
                searchDonor();
                break;

            case 3:
                submitRequest();
                break;

            case 4:
                adminPanel();
                break;

            case 5:
                printf("\nThank you for using LifeLink!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 5);

    return 0;
}

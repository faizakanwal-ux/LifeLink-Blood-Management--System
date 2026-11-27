
#include <stdio.h>
#include <string.h>
#include "lifelink.h"

void searchDonor(void)
{
    FILE *fp;
    struct Donor donor;

    int choice;
    int found = 0;

    char searchBlood[5];
    char searchCity[30];

    printf("\n====================================\n");
    printf("          DONOR SEARCH\n");
    printf("====================================\n");

    printf("\n1. Search by Blood Group");
    printf("\n2. Search by City");
    printf("\n3. Search by Blood Group and City");
    printf("\n4. Back to Main Menu");

    printf("\n\nEnter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("\nInvalid input!\n");
        while (getchar() != '\n');
        return;
    }

    // Clear the Enter key left by scanf
    while (getchar() != '\n');

    if (choice == 4)
    {
        return;
    }

    if (choice < 1 || choice > 3)
    {
        printf("\nInvalid choice! Try again.\n");
        return;
    }

    if (choice == 1 || choice == 3)
    {
        printf("\nEnter Blood Group: ");
        fgets(searchBlood, sizeof(searchBlood), stdin);
        searchBlood[strcspn(searchBlood, "\n")] = '\0';
    }

    if (choice == 2 || choice == 3)
    {
        printf("Enter City: ");
        fgets(searchCity, sizeof(searchCity), stdin);
        searchCity[strcspn(searchCity, "\n")] = '\0';
    }

    // Open donor file for reading
    fp = fopen("donors.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo donor records available yet.\n");
        return;
    }

    printf("\n====================================\n");
    printf("          SEARCH RESULTS\n");
    printf("====================================\n");

    // Read donor records one by one
    while (fread(&donor, sizeof(struct Donor), 1, fp) == 1)
    {
        int match = 0;

        if (choice == 1)
        {
            if (strcmp(donor.bloodGroup, searchBlood) == 0)
            {
                match = 1;
            }
        }

        else if (choice == 2)
        {
            if (strcmp(donor.city, searchCity) == 0)
            {
                match = 1;
            }
        }

        else if (choice == 3)
        {
            if (strcmp(donor.bloodGroup, searchBlood) == 0 &&
                strcmp(donor.city, searchCity) == 0)
            {
                match = 1;
            }
        }

        // Display matching donor
        if (match == 1)
        {
            printf("\nDonor ID: %d", donor.id);
            printf("\nName: %s", donor.name);
            printf("\nAge: %d", donor.age);
            printf("\nBlood Group: %s", donor.bloodGroup);
            printf("\nCity: %s", donor.city);
            printf("\nPhone: %s", donor.phone);
            printf("\n------------------------------------");

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\nNo matching donor found.\n");
    }

    fclose(fp);
}
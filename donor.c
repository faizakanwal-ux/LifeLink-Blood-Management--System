
#include <stdio.h>
#include <string.h>
#include "lifelink.h"

int isValidBloodGroup(char bloodGroup[])
{
    if (strcmp(bloodGroup, "A+") == 0 ||
        strcmp(bloodGroup, "A-") == 0 ||
        strcmp(bloodGroup, "B+") == 0 ||
        strcmp(bloodGroup, "B-") == 0 ||
        strcmp(bloodGroup, "AB+") == 0 ||
        strcmp(bloodGroup, "AB-") == 0 ||
        strcmp(bloodGroup, "O+") == 0 ||
        strcmp(bloodGroup, "O-") == 0)
    {
        return 1;
    }

    return 0;
}

void registerDonor(void)
{
    struct Donor donor;
    struct Donor temp;

    FILE *fp;
    int nextID = 1001;

    printf("\n====================================\n");
    printf("         DONOR REGISTRATION\n");
    printf("====================================\n");

    // Generate the next donor ID
    fp = fopen("donors.dat", "rb");

    if (fp != NULL)
    {
        while (fread(&temp, sizeof(struct Donor), 1, fp) == 1)
        {
            if (temp.id >= nextID)
            {
                nextID = temp.id + 1;
            }
        }

        fclose(fp);
    }

    donor.id = nextID;

    // Take donor information
    printf("\nEnter Donor Name: ");
    fgets(donor.name, sizeof(donor.name), stdin);
    donor.name[strcspn(donor.name, "\n")] = '\0';
    if (strlen(donor.name) == 0)
{
    printf("\nName cannot be empty!\n");
    return;
}

    printf("Enter Age: ");

    char ageInput[20];

    if (fgets(ageInput, sizeof(ageInput), stdin) == NULL ||
        sscanf(ageInput, "%d", &donor.age) != 1 ||
        donor.age < 1 || donor.age > 120)
    {
        printf("\nInvalid age! Registration cancelled.\n");
        return;
    }

    printf("Enter Blood Group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    fgets(donor.bloodGroup, sizeof(donor.bloodGroup), stdin);
    donor.bloodGroup[strcspn(donor.bloodGroup, "\n")] = '\0';
    if (isValidBloodGroup(donor.bloodGroup) == 0)
{
    printf("\nInvalid blood group! Registration cancelled.\n");
    return;
}

    printf("Enter City: ");
    fgets(donor.city, sizeof(donor.city), stdin);
    donor.city[strcspn(donor.city, "\n")] = '\0';
    if (strlen(donor.city) == 0)
{
    printf("\nCity cannot be empty!\n");
    return;
}

    printf("Enter Phone Number: ");
    fgets(donor.phone, sizeof(donor.phone), stdin);
    donor.phone[strcspn(donor.phone, "\n")] = '\0';
    if (strlen(donor.phone) == 0)
{
    printf("\nPhone number cannot be empty!\n");
    return;
}

    // Save donor information
    fp = fopen("donors.dat", "ab");

    if (fp == NULL)
    {
        printf("\nError! Could not open donor file.\n");
        return;
    }

    if (fwrite(&donor, sizeof(struct Donor), 1, fp) == 1)
    {
        printf("\n====================================\n");
        printf("    DONOR REGISTERED SUCCESSFULLY!\n");
        printf("====================================\n");

        printf("Donor ID: %d\n", donor.id);
        printf("Name: %s\n", donor.name);
        printf("Blood Group: %s\n", donor.bloodGroup);
        printf("City: %s\n", donor.city);
    }
    else
    {
        printf("\nError! Could not save donor information.\n");
    }

    fclose(fp);
}
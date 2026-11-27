
#include <stdio.h>
#include <string.h>
#include "lifelink.h"

void submitRequest(void)
{
    struct Request request;
    struct Request temp;

    FILE *fp;
    int nextID = 5001;
    int ch;

    // Clear the Enter key left by the main menu's scanf
    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("\n====================================\n");
    printf("      EMERGENCY BLOOD REQUEST\n");
    printf("====================================\n");

    // Generate the next request ID
    fp = fopen("requests.dat", "rb");

    if (fp != NULL)
    {
        while (fread(&temp, sizeof(struct Request), 1, fp) == 1)
        {
            if (temp.requestID >= nextID)
            {
                nextID = temp.requestID + 1;
            }
        }

        fclose(fp);
    }

    request.requestID = nextID;

    // Take patient information
    printf("\nEnter Patient Name: ");
    fgets(request.patientName, sizeof(request.patientName), stdin);
    request.patientName[strcspn(request.patientName, "\n")] = '\0';

    if (strlen(request.patientName) == 0)
    {
        printf("\nPatient name cannot be empty!\n");
        return;
    }

    printf("Enter Blood Group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    fgets(request.bloodGroup, sizeof(request.bloodGroup), stdin);
    request.bloodGroup[strcspn(request.bloodGroup, "\n")] = '\0';

    printf("Enter Hospital Name: ");
    fgets(request.hospital, sizeof(request.hospital), stdin);
    request.hospital[strcspn(request.hospital, "\n")] = '\0';

    printf("Enter City: ");
    fgets(request.city, sizeof(request.city), stdin);
    request.city[strcspn(request.city, "\n")] = '\0';

    printf("Enter Contact Number: ");
    fgets(request.phone, sizeof(request.phone), stdin);
    request.phone[strcspn(request.phone, "\n")] = '\0';

    if (strlen(request.bloodGroup) == 0 ||
        strlen(request.hospital) == 0 ||
        strlen(request.city) == 0 ||
        strlen(request.phone) == 0)
    {
        printf("\nAll fields are required! Request cancelled.\n");
        return;
    }

    // 0 represents Pending status
    request.status = 0;

    // Save request information
    fp = fopen("requests.dat", "ab");

    if (fp == NULL)
    {
        printf("\nError! Could not open request file.\n");
        return;
    }

    if (fwrite(&request, sizeof(struct Request), 1, fp) == 1)
    {
        printf("\n====================================\n");
        printf("   REQUEST SUBMITTED SUCCESSFULLY!\n");
        printf("====================================\n");

        printf("Request ID: %d\n", request.requestID);
        printf("Patient Name: %s\n", request.patientName);
        printf("Blood Group: %s\n", request.bloodGroup);
        printf("Hospital: %s\n", request.hospital);
        printf("City: %s\n", request.city);
        printf("Contact: %s\n", request.phone);
        printf("Status: Pending\n");
    }
    else
    {
        printf("\nError! Could not save the request.\n");
    }

    fclose(fp);
}
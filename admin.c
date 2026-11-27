
#include <stdio.h>
#include <string.h>
#include "lifelink.h"

// Read an integer safely
int readAdminNumber(const char prompt[])
{
    char input[30];
    int number;

    printf("%s", prompt);

    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        return -1;
    }

    if (sscanf(input, "%d", &number) != 1)
    {
        return -1;
    }

    return number;
}

// Display all registered donors
void viewAllDonors(void)
{
    FILE *fp;
    struct Donor donor;
    int count = 0;

    fp = fopen("donors.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo donor records found.\n");
        return;
    }

    printf("\n========== ALL REGISTERED DONORS ==========\n");

    while (fread(&donor, sizeof(struct Donor), 1, fp) == 1)
    {
        printf("\nDonor ID: %d", donor.id);
        printf("\nName: %s", donor.name);
        printf("\nAge: %d", donor.age);
        printf("\nBlood Group: %s", donor.bloodGroup);
        printf("\nCity: %s", donor.city);
        printf("\nPhone: %s", donor.phone);
        printf("\n-------------------------------------------");

        count++;
    }

    printf("\n\nTotal Donors: %d\n", count);

    fclose(fp);
}

// Display all emergency requests
void viewAllRequests(void)
{
    FILE *fp;
    struct Request request;
    int count = 0;

    fp = fopen("requests.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo emergency requests found.\n");
        return;
    }

    printf("\n========== ALL BLOOD REQUESTS ==========\n");

    while (fread(&request, sizeof(struct Request), 1, fp) == 1)
    {
        printf("\nRequest ID: %d", request.requestID);
        printf("\nPatient Name: %s", request.patientName);
        printf("\nBlood Group: %s", request.bloodGroup);
        printf("\nHospital: %s", request.hospital);
        printf("\nCity: %s", request.city);
        printf("\nContact: %s", request.phone);

        if (request.status == 0)
        {
            printf("\nStatus: Pending");
        }
        else if (request.status == 1)
        {
            printf("\nStatus: Fulfilled");
        }
        else
        {
            printf("\nStatus: Unknown");
        }

        printf("\n---------------------------------------");

        count++;
    }

    printf("\n\nTotal Requests: %d\n", count);

    fclose(fp);
}

// Display only pending or fulfilled requests
void viewRequestsByStatus(int requiredStatus)
{
    FILE *fp;
    struct Request request;
    int found = 0;

    fp = fopen("requests.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo request records found.\n");
        return;
    }

    if (requiredStatus == 0)
    {
        printf("\n========== PENDING REQUESTS ==========\n");
    }
    else
    {
        printf("\n========== FULFILLED REQUESTS ==========\n");
    }

    while (fread(&request, sizeof(struct Request), 1, fp) == 1)
    {
        if (request.status == requiredStatus)
        {
            printf("\nRequest ID: %d", request.requestID);
            printf("\nPatient Name: %s", request.patientName);
            printf("\nBlood Group: %s", request.bloodGroup);
            printf("\nHospital: %s", request.hospital);
            printf("\nCity: %s", request.city);
            printf("\nContact: %s", request.phone);

            if (request.status == 0)
            {
                printf("\nStatus: Pending");
            }
            else
            {
                printf("\nStatus: Fulfilled");
            }

            printf("\n---------------------------------------");

            found++;
        }
    }

    if (found == 0)
    {
        printf("\nNo matching requests found.\n");
    }

    printf("\nTotal matching requests: %d\n", found);

    fclose(fp);
}

// Search for a request using its ID
void searchRequestByID(void)
{
    FILE *fp;
    struct Request request;
    int id;
    int found = 0;

    id = readAdminNumber("\nEnter Request ID: ");

    if (id <= 0)
    {
        printf("\nInvalid Request ID.\n");
        return;
    }

    fp = fopen("requests.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo request records found.\n");
        return;
    }

    while (fread(&request, sizeof(struct Request), 1, fp) == 1)
    {
        if (request.requestID == id)
        {
            printf("\n========== REQUEST DETAILS ==========\n");

            printf("\nRequest ID: %d", request.requestID);
            printf("\nPatient Name: %s", request.patientName);
            printf("\nBlood Group: %s", request.bloodGroup);
            printf("\nHospital: %s", request.hospital);
            printf("\nCity: %s", request.city);
            printf("\nContact: %s", request.phone);

            if (request.status == 0)
            {
                printf("\nStatus: Pending\n");
            }
            else if (request.status == 1)
            {
                printf("\nStatus: Fulfilled\n");
            }

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nRequest ID not found.\n");
    }

    fclose(fp);
}

// Update a pending request to fulfilled
void updateRequestStatus(void)
{
    FILE *fp;
    struct Request request;
    int id;
    int found = 0;

    id = readAdminNumber("\nEnter Request ID to update: ");

    if (id <= 0)
    {
        printf("\nInvalid Request ID.\n");
        return;
    }

    fp = fopen("requests.dat", "rb+");

    if (fp == NULL)
    {
        printf("\nNo request records found.\n");
        return;
    }

    while (fread(&request, sizeof(struct Request), 1, fp) == 1)
    {
        if (request.requestID == id)
        {
            found = 1;

            if (request.status == 1)
            {
                printf("\nThis request is already fulfilled.\n");
            }
            else if (request.status == 0)
            {
                request.status = 1;

                // Move back to the current record
                if (fseek(fp, -(long)sizeof(struct Request), SEEK_CUR) != 0)
                {
                    printf("\nError locating the request record.\n");
                }
                else if (fwrite(&request, sizeof(struct Request), 1, fp) == 1)
                {
                    printf("\nRequest status updated successfully!\n");
                    printf("Request ID: %d\n", request.requestID);
                    printf("New Status: Fulfilled\n");
                }
                else
                {
                    printf("\nError updating request status.\n");
                }
            }

            break;
        }
    }

    if (found == 0)
    {
        printf("\nRequest ID not found.\n");
    }

    fclose(fp);
}

// Generate a summary report
void summaryReport(void)
{
    FILE *fp;

    struct Donor donor;
    struct Request request;

    int donorCount = 0;
    int requestCount = 0;
    int pendingCount = 0;
    int fulfilledCount = 0;

    fp = fopen("donors.dat", "rb");

    if (fp != NULL)
    {
        while (fread(&donor, sizeof(struct Donor), 1, fp) == 1)
        {
            donorCount++;
        }

        fclose(fp);
    }

    fp = fopen("requests.dat", "rb");

    if (fp != NULL)
    {
        while (fread(&request, sizeof(struct Request), 1, fp) == 1)
        {
            requestCount++;

            if (request.status == 0)
            {
                pendingCount++;
            }
            else if (request.status == 1)
            {
                fulfilledCount++;
            }
        }

        fclose(fp);
    }

    printf("\n========== LIFELINK SUMMARY REPORT ==========\n");

    printf("\nTotal Registered Donors: %d", donorCount);
    printf("\nTotal Blood Requests: %d", requestCount);
    printf("\nPending Requests: %d", pendingCount);
    printf("\nFulfilled Requests: %d", fulfilledCount);

    printf("\n============================================\n");
}

// Main admin panel
void adminPanel(void)
{
    char username[30];
    char password[30];

    int choice;
    int ch;

    // Clear the Enter key left by main menu scanf
    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("\n====================================\n");
    printf("             ADMIN LOGIN\n");
    printf("====================================\n");

    printf("\nUsername: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    // Demo credentials
    if (strcmp(username, "admin") != 0 ||
        strcmp(password, "1234") != 0)
    {
        printf("\nInvalid username or password!\n");
        return;
    }

    printf("\nLogin successful! Welcome, Admin.\n");

    do
    {
        printf("\n====================================\n");
        printf("             ADMIN PANEL\n");
        printf("====================================\n");

        printf("\n1. View All Donors");
        printf("\n2. View All Requests");
        printf("\n3. View Pending Requests");
        printf("\n4. View Fulfilled Requests");
        printf("\n5. Search Request by ID");
        printf("\n6. Update Request Status");
        printf("\n7. View Summary Report");
        printf("\n8. Logout");

        choice = readAdminNumber("\n\nEnter your choice: ");

        switch (choice)
        {
            case 1:
                viewAllDonors();
                break;

            case 2:
                viewAllRequests();
                break;

            case 3:
                viewRequestsByStatus(0);
                break;

            case 4:
                viewRequestsByStatus(1);
                break;

            case 5:
                searchRequestByID();
                break;

            case 6:
                updateRequestStatus();
                break;

            case 7:
                summaryReport();
                break;

            case 8:
                printf("\nAdmin logged out successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 8);
}
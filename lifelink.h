
#ifndef LIFELINK_H
#define LIFELINK_H

// Donor information
struct Donor
{
    int id;
    char name[50];
    int age;
    char bloodGroup[5];
    char city[30];
    char phone[20];
};

// Emergency blood request information
struct Request
{
    int requestID;
    char patientName[50];
    char bloodGroup[5];
    char hospital[50];
    char city[30];
    char phone[20];
    int status;
};

// Function declarations
void registerDonor(void);
void searchDonor(void);
void submitRequest(void);
void adminPanel(void);

#endif
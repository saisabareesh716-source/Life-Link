#ifndef BLOODBANK_H
#define BLOODBANK_H

#include <stdio.h>

#define MAX_DONORS 300
#define MAX_GROUPS 8

typedef union {
    char donorCardNumber[25];
    char collegeID[25];
} DonorID;

typedef struct {
    int id;
    char name[60];
    int age;
    char phone[20];
    char bloodGroup[4];
    int idType;              /* 1 = donor card, 2 = college ID */
    DonorID identity;
} Donor;

typedef struct {
    char bloodGroup[4];
    int units;
} BloodUnit;

typedef struct {
    int requestID;
    char requesterName[60];
    char bloodGroup[4];
    int units;
    char status[20];
} BloodRequest;

typedef struct {
    int donorID;
    char bloodGroup[4];
    int units;
    char donationDate[20];
} Donation;

/* Defined in config.c and shared across source files. */
extern int lowStockThreshold;

/* Common input helpers from utility.c */
int readInt(const char *prompt);
void readLine(const char *prompt, char *buffer, int size);

/* Donor module */
void registerDonor(void);
void displayDonors(void);
int donorExists(int donorID);
int getDonorBloodGroup(int donorID, char *groupOut);

/* Search module */
void searchDonor(void);
void searchByDonorID(int donorID);
void searchByBloodGroup(const char *group);

/* Stock module */
void initializeStock(void);
void updateBloodStock(void);
void displayBloodStock(void);
void checkAvailability(void);
int getStock(const char *group);
int changeBloodStock(const char *group, int change);

/* Donation module */
void recordDonation(void);
void viewDonationHistory(void);

/* Emergency request module */
void requestBlood(void);
void viewBloodRequests(void);

#endif

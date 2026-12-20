#include "bloodbank.h"
#include <string.h>
#include <stdlib.h>

static int donorCount = 0; /* static: retains its value between calls */

static int validBloodGroup(const char *group)
{
    const char *groups[MAX_GROUPS] = {
        "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
    };
    int i;
    for (i = 0; i < MAX_GROUPS; i++) {
        if (strcmp(group, groups[i]) == 0) return 1;
    }
    return 0;
}

void registerDonor(void)
{
    Donor donor;
    FILE *fp;
    int duplicate;

    donor.id = readInt("Enter donor ID (number): ");
    if (donor.id <= 0) {
        printf("Donor ID must be positive.\n");
        return;
    }

    duplicate = donorExists(donor.id);
    if (duplicate) {
        printf("A donor with this ID already exists.\n");
        return;
    }

    readLine("Enter donor name: ", donor.name, sizeof(donor.name));
    donor.age = readInt("Enter donor age: ");
    if (donor.age < 18 || donor.age > 65) {
        printf("For this classroom demo, donor age must be between 18 and 65.\n");
        return;
    }

    readLine("Enter phone number: ", donor.phone, sizeof(donor.phone));
    readLine("Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ",
             donor.bloodGroup, sizeof(donor.bloodGroup));

    if (!validBloodGroup(donor.bloodGroup)) {
        printf("Invalid blood group. Donor not registered.\n");
        return;
    }

    donor.idType = readInt("Identification type (1 = Donor Card, 2 = College ID): ");
    if (donor.idType == 1) {
        readLine("Enter donor card number: ", donor.identity.donorCardNumber,
                 sizeof(donor.identity.donorCardNumber));
    } else if (donor.idType == 2) {
        readLine("Enter college ID: ", donor.identity.collegeID,
                 sizeof(donor.identity.collegeID));
    } else {
        printf("Invalid identification type. Donor not registered.\n");
        return;
    }

    fp = fopen("donors.txt", "a");
    if (fp == NULL) {
        printf("Could not open donors.txt.\n");
        return;
    }

    if (donor.idType == 1) {
        fprintf(fp, "%d|%s|%d|%s|%s|1|%s\n", donor.id, donor.name,
                donor.age, donor.phone, donor.bloodGroup,
                donor.identity.donorCardNumber);
    } else {
        fprintf(fp, "%d|%s|%d|%s|%s|2|%s\n", donor.id, donor.name,
                donor.age, donor.phone, donor.bloodGroup,
                donor.identity.collegeID);
    }
    fclose(fp);

    donorCount++;
    printf("Donor registered successfully. (Registrations this session: %d)\n",
           donorCount);
}

void displayDonors(void)
{
    FILE *fp = fopen("donors.txt", "r");
    Donor donor;
    char identity[25];
    int count = 0;

    if (fp == NULL) {
        printf("No donor records found yet.\n");
        return;
    }

    printf("\n%-8s %-20s %-5s %-15s %-6s %-15s\n",
           "ID", "NAME", "AGE", "PHONE", "GROUP", "IDENTIFICATION");
    printf("--------------------------------------------------------------------------\n");

    while (fscanf(fp, "%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]\n",
                  &donor.id, donor.name, &donor.age, donor.phone,
                  donor.bloodGroup, &donor.idType, identity) == 7) {
        printf("%-8d %-20s %-5d %-15s %-6s %-15s\n",
               donor.id, donor.name, donor.age, donor.phone,
               donor.bloodGroup, identity);
        count++;
    }
    fclose(fp);

    if (count == 0) printf("No valid donor records found.\n");
}

int donorExists(int donorID)
{
    FILE *fp = fopen("donors.txt", "r");
    Donor donor;
    char identity[25];

    if (fp == NULL) return 0;

    while (fscanf(fp, "%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]\n",
                  &donor.id, donor.name, &donor.age, donor.phone,
                  donor.bloodGroup, &donor.idType, identity) == 7) {
        if (donor.id == donorID) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int getDonorBloodGroup(int donorID, char *groupOut)
{
    FILE *fp = fopen("donors.txt", "r");
    Donor donor;
    char identity[25];

    if (fp == NULL) return 0;

    while (fscanf(fp, "%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]\n",
                  &donor.id, donor.name, &donor.age, donor.phone,
                  donor.bloodGroup, &donor.idType, identity) == 7) {
        if (donor.id == donorID) {
            strcpy(groupOut, donor.bloodGroup);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

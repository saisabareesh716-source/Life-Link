#include "bloodbank.h"
#include <string.h>

void searchDonor(void)
{
    int choice;
    char group[10];

    printf("\n1. Search by donor ID\n");
    printf("2. Search by blood group\n");
    choice = readInt("Choose search type: ");

    if (choice == 1) {
        int id = readInt("Enter donor ID: ");
        searchByDonorID(id);
    } else if (choice == 2) {
        readLine("Enter blood group: ", group, sizeof(group));
        searchByBloodGroup(group);
    } else {
        printf("Invalid search option.\n");
    }
}

void searchByDonorID(int donorID)
{
    FILE *fp = fopen("donors.txt", "r");
    Donor donor;
    char identity[25];

    if (fp == NULL) {
        printf("No donor records available.\n");
        return;
    }

    while (fscanf(fp, "%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]\n",
                  &donor.id, donor.name, &donor.age, donor.phone,
                  donor.bloodGroup, &donor.idType, identity) == 7) {
        if (donor.id == donorID) {
            printf("\nDonor found: ID=%d, Name=%s, Age=%d, Phone=%s, Blood Group=%s\n",
                   donor.id, donor.name, donor.age, donor.phone, donor.bloodGroup);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("No donor found with ID %d.\n", donorID);
}

void searchByBloodGroup(const char *group)
{
    FILE *fp = fopen("donors.txt", "r");
    Donor donor;
    char identity[25];
    int found = 0;
    register int i; /* register: intended for a frequently used loop counter */

    if (fp == NULL) {
        printf("No donor records available.\n");
        return;
    }

    printf("\nDonors with blood group %s:\n", group);
    while (fscanf(fp, "%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]\n",
                  &donor.id, donor.name, &donor.age, donor.phone,
                  donor.bloodGroup, &donor.idType, identity) == 7) {
        if (strcmp(donor.bloodGroup, group) == 0) {
            printf("ID: %d | Name: %s | Phone: %s\n",
                   donor.id, donor.name, donor.phone);
            found = 1;
        }
    }
    fclose(fp);

    if (!found) printf("No donors found for this blood group.\n");
    (void)i; /* register is a compiler hint; no special speed is guaranteed. */
}

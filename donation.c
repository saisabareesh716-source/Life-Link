#include "bloodbank.h"
#include <string.h>

void recordDonation(void)
{
    Donation donation;
    FILE *fp;
    char registeredGroup[4];

    donation.donorID = readInt("Enter donor ID: ");
    if (!getDonorBloodGroup(donation.donorID, registeredGroup)) {
        printf("Donor ID not found. Register the donor first.\n");
        return;
    }

    strcpy(donation.bloodGroup, registeredGroup);
    donation.units = readInt("Enter donated units (classroom demo): ");
    if (donation.units <= 0) {
        printf("Donation units must be greater than zero.\n");
        return;
    }

    readLine("Enter donation date (DD-MM-YYYY): ",
             donation.donationDate, sizeof(donation.donationDate));

    fp = fopen("donations.txt", "a");
    if (fp == NULL) {
        printf("Could not open donations.txt.\n");
        return;
    }

    fprintf(fp, "%d|%s|%d|%s\n", donation.donorID,
            donation.bloodGroup, donation.units, donation.donationDate);
    fclose(fp);

    if (!changeBloodStock(donation.bloodGroup, donation.units)) {
        printf("Warning: donation was recorded but stock could not be updated. Please check stock.txt.\n");
        return;
    }

    printf("Donation recorded and stock updated.\n");
    printf("This is a software demonstration; actual donation eligibility and collection quantities are determined by medical staff.\n");
}

void viewDonationHistory(void)
{
    FILE *fp = fopen("donations.txt", "r");
    Donation donation;
    int found = 0;

    if (fp == NULL) {
        printf("No donation history available.\n");
        return;
    }

    printf("\nDonor ID | Blood Group | Units | Date\n");
    printf("--------------------------------------\n");
    while (fscanf(fp, "%d|%3[^|]|%d|%19[^\n]\n",
                  &donation.donorID, donation.bloodGroup,
                  &donation.units, donation.donationDate) == 4) {
        printf("%8d | %-11s | %5d | %s\n",
               donation.donorID, donation.bloodGroup,
               donation.units, donation.donationDate);
        found = 1;
    }
    fclose(fp);

    if (!found) printf("No donation records found.\n");
}

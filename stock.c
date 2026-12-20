#include "bloodbank.h"
#include <string.h>

static const char *bloodGroups[MAX_GROUPS] = {
    "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
};

void initializeStock(void)
{
    FILE *fp = fopen("stock.txt", "r");
    int i;

    if (fp != NULL) {
        fclose(fp);
        return;
    }

    fp = fopen("stock.txt", "w");
    if (fp == NULL) {
        printf("Could not create stock.txt.\n");
        return;
    }

    for (i = 0; i < MAX_GROUPS; i++) {
        fprintf(fp, "%s 0\n", bloodGroups[i]);
    }
    fclose(fp);
}

static int findGroupIndex(const char *group)
{
    int i;
    for (i = 0; i < MAX_GROUPS; i++) {
        if (strcmp(group, bloodGroups[i]) == 0) return i;
    }
    return -1;
}

int getStock(const char *group)
{
    FILE *fp;
    BloodUnit units[MAX_GROUPS];
    int count = 0;
    int i, result = 0;

    initializeStock();
    fp = fopen("stock.txt", "r");
    if (fp == NULL) return 0;

    while (count < MAX_GROUPS &&
           fscanf(fp, "%3s %d", units[count].bloodGroup, &units[count].units) == 2) {
        count++;
    }
    fclose(fp);

    for (i = 0; i < count; i++) {
        if (strcmp(units[i].bloodGroup, group) == 0) {
            result = units[i].units;
            break;
        }
    }
    return result;
}

int changeBloodStock(const char *group, int change)
{
    FILE *fp;
    BloodUnit units[MAX_GROUPS];
    int count = 0, i, index;

    initializeStock();
    index = findGroupIndex(group);
    if (index < 0) return 0;

    fp = fopen("stock.txt", "r");
    if (fp == NULL) return 0;

    while (count < MAX_GROUPS &&
           fscanf(fp, "%3s %d", units[count].bloodGroup, &units[count].units) == 2) {
        count++;
    }
    fclose(fp);

    if (count != MAX_GROUPS) return 0;

    if (units[index].units + change < 0) {
        printf("Insufficient stock. Available units: %d\n", units[index].units);
        return 0;
    }

    units[index].units += change;

    fp = fopen("stock.txt", "w");
    if (fp == NULL) return 0;

    for (i = 0; i < MAX_GROUPS; i++) {
        fprintf(fp, "%s %d\n", units[i].bloodGroup, units[i].units);
    }
    fclose(fp);
    return 1;
}

void displayBloodStock(void)
{
    FILE *fp;
    BloodUnit unit;

    initializeStock();
    fp = fopen("stock.txt", "r");
    if (fp == NULL) {
        printf("Unable to read stock.\n");
        return;
    }

    printf("\n========== BLOOD STOCK =========\n");
    printf("%-12s %s\n", "BLOOD GROUP", "UNITS");
    while (fscanf(fp, "%3s %d", unit.bloodGroup, &unit.units) == 2) {
        printf("%-12s %d\n", unit.bloodGroup, unit.units);
    }
    printf("=================================\n");
    fclose(fp);
}

void checkAvailability(void)
{
    char group[10];
    int required, available;

    readLine("Enter required blood group: ", group, sizeof(group));
    required = readInt("Enter required units: ");
    if (required <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    available = getStock(group);
    printf("Available units of %s: %d\n", group, available);
    if (available >= required) {
        printf("Stock quantity is sufficient. Clinical compatibility must still be verified by professionals.\n");
    } else {
        printf("Insufficient stock. Please contact the blood bank.\n");
    }
}

void updateBloodStock(void)
{
    char group[10];
    int units, choice, change;

    readLine("Enter blood group: ", group, sizeof(group));
    units = readInt("Enter number of units: ");
    if (units <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    printf("1. Add units\n2. Remove units\n");
    choice = readInt("Choose operation: ");

    if (choice == 1) change = units;
    else if (choice == 2) change = -units;
    else {
        printf("Invalid operation.\n");
        return;
    }

    if (changeBloodStock(group, change)) {
        printf("Blood stock updated successfully.\n");
    } else {
        printf("Stock update failed. Check the blood group and available quantity.\n");
    }
}

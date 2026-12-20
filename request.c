#include "bloodbank.h"
#include <string.h>

void requestBlood(void)
{
    BloodRequest request;
    FILE *fp;
    int available;

    request.requestID = readInt("Enter request ID: ");
    readLine("Enter requester / hospital name: ",
             request.requesterName, sizeof(request.requesterName));
    readLine("Enter required blood group: ",
             request.bloodGroup, sizeof(request.bloodGroup));
    request.units = readInt("Enter required units: ");

    if (request.units <= 0) {
        printf("Requested units must be greater than zero.\n");
        return;
    }

    available = getStock(request.bloodGroup);
    if (available >= request.units) {
        strcpy(request.status, "FULFILLED");
        if (!changeBloodStock(request.bloodGroup, -request.units)) {
            printf("Could not update stock. Request was not saved.\n");
            return;
        }
    } else {
        strcpy(request.status, "PENDING");
    }

    fp = fopen("requests.txt", "a");
    if (fp == NULL) {
        printf("Could not open requests.txt.\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%d|%s\n", request.requestID,
            request.requesterName, request.bloodGroup,
            request.units, request.status);
    fclose(fp);

    if (strcmp(request.status, "FULFILLED") == 0) {
        printf("Request fulfilled in the simulation. Remaining stock: %d units.\n",
               getStock(request.bloodGroup));
    } else {
        printf("Emergency alert: insufficient stock. Request saved as PENDING.\n");
        if (available <= lowStockThreshold) {
            printf("LOW-STOCK ALERT: %s has only %d units.\n",
                   request.bloodGroup, available);
        }
    }
    printf("All real blood requests require clinical verification and approval.\n");
}

void viewBloodRequests(void)
{
    FILE *fp = fopen("requests.txt", "r");
    BloodRequest request;
    int found = 0;

    if (fp == NULL) {
        printf("No blood requests available.\n");
        return;
    }

    printf("\nRequest ID | Requester | Group | Units | Status\n");
    printf("------------------------------------------------\n");
    while (fscanf(fp, "%d|%59[^|]|%3[^|]|%d|%19[^\n]\n",
                  &request.requestID, request.requesterName,
                  request.bloodGroup, &request.units, request.status) == 5) {
        printf("%10d | %-20s | %-5s | %5d | %s\n",
               request.requestID, request.requesterName,
               request.bloodGroup, request.units, request.status);
        found = 1;
    }
    fclose(fp);

    if (!found) printf("No request records found.\n");
}

/*
 * reports.c
 * Searching, slot lists, and the parking / revenue report.
 */

#include <stdio.h>
#include <string.h>
#include "parking.h"
#include "utilities.h"

#define REPORT_FILE "parking_report.txt"

/* Name of a vehicle type, for printing */
static const char *typeName(VehicleType type)
{
    if (type == TWO_WHEELER) {
        return "Two-Wheeler";
    }
    return "Four-Wheeler";
}

/* Returns the position of a parked vehicle, or -1 if it is not parked */
int searchVehicle(const ParkingSlot *slots, int count, const char *vehicleNumber)
{
    const ParkingSlot *p;

    for (p = slots; p < slots + count; p++) {
        if (p->occupied && strcmp(p->vehicleNumber, vehicleNumber) == 0) {
            return (int)(p - slots);
        }
    }
    return -1;
}

/* Menu option 4 */
void searchVehicleMenu(const ParkingSlot *slots, int count)
{
    char vehicleNumber[20];
    char timeText[30];
    int index;
    const ParkingSlot *slot;

    readString("Enter vehicle number to search: ", vehicleNumber, sizeof(vehicleNumber));
    toUpperCase(vehicleNumber);

    index = searchVehicle(slots, count, vehicleNumber);
    if (index == -1) {
        printf("Vehicle %s was not found.\n", vehicleNumber);
        return;
    }

    slot = slots + index;
    formatTime(slot->entryTime, timeText, sizeof(timeText));
    printf("\nVehicle found\n");
    printf("Slot    : %d\n", slot->slotNumber);
    printf("Owner   : %s\n", slot->ownerName);
    printf("Type    : %s\n", slot->vehicleType);
    printf("Entry   : %s\n", timeText);
}

/* ---------- slot lists (options 1, 6, 7) ---------- */

static void printSlotHeader(void)
{
    printf("%-6s %-9s %-13s %-18s %-13s %-16s\n",
           "Slot", "Status", "Vehicle No", "Owner", "Type", "Entry Time");
    printLine('-', 80);
}

static void printSlotRow(const ParkingSlot *p)
{
    char timeText[30];

    if (p->occupied) {
        formatTime(p->entryTime, timeText, sizeof(timeText));
        printf("%-6d %-9s %-13s %-18.18s %-13s %-16s\n",
               p->slotNumber, "Occupied", p->vehicleNumber,
               p->ownerName, p->vehicleType, timeText);
    } else {
        printf("%-6d %-9s\n", p->slotNumber, "Vacant");
    }
}

void displaySlots(const ParkingSlot *slots, int count)
{
    const ParkingSlot *p;

    printf("\nAll parking slots\n");
    printSlotHeader();
    for (p = slots; p < slots + count; p++) {
        printSlotRow(p);
    }
}

void displayOccupiedSlots(const ParkingSlot *slots, int count)
{
    const ParkingSlot *p;
    int found = 0;

    printf("\nOccupied slots\n");
    printSlotHeader();
    for (p = slots; p < slots + count; p++) {
        if (p->occupied) {
            printSlotRow(p);
            found++;
        }
    }
    if (found == 0) {
        printf("No occupied slots.\n");
    }
}

void displayVacantSlots(const ParkingSlot *slots, int count)
{
    const ParkingSlot *p;
    int found = 0;

    printf("\nVacant slots\n");
    printSlotHeader();
    for (p = slots; p < slots + count; p++) {
        if (!p->occupied) {
            printSlotRow(p);
            found++;
        }
    }
    if (found == 0) {
        printf("No vacant slots. The lot is full.\n");
    }
}

/* ---------- report (option 8) ---------- */

/* Writes the report to any output: the screen (stdout) or a file */
static void writeReport(FILE *out, const ParkingSlot *slots, int slotCount,
                        const ParkingRecord *recs, int recCount)
{
    const ParkingSlot *p;
    int i;
    int occupied = 0;
    int twoWheelers = 0;
    int fourWheelers = 0;
    float totalRevenue = 0.0f;
    float twoRevenue = 0.0f;
    float fourRevenue = 0.0f;
    char entryText[30];
    char exitText[30];

    for (p = slots; p < slots + slotCount; p++) {
        if (p->occupied) {
            occupied++;
        }
    }
    for (i = 0; i < recCount; i++) {
        totalRevenue += recs[i].fee;
        if (recs[i].type == TWO_WHEELER) {
            twoWheelers++;
            twoRevenue += recs[i].fee;
        } else {
            fourWheelers++;
            fourRevenue += recs[i].fee;
        }
    }

    fprintf(out, "\n========== PARKING AND REVENUE REPORT ==========\n");
    fprintf(out, "Total slots          : %d\n", slotCount);
    fprintf(out, "Occupied slots       : %d\n", occupied);
    fprintf(out, "Vacant slots         : %d\n", slotCount - occupied);
    fprintf(out, "Completed parkings   : %d\n", recCount);
    fprintf(out, "Two-wheeler visits   : %d (Rs. %.2f)\n", twoWheelers, twoRevenue);
    fprintf(out, "Four-wheeler visits  : %d (Rs. %.2f)\n", fourWheelers, fourRevenue);
    fprintf(out, "Total revenue        : Rs. %.2f\n", totalRevenue);

    fprintf(out, "\nCompleted parking records\n");
    if (recCount == 0) {
        fprintf(out, "No completed parking records yet.\n");
    } else {
        fprintf(out, "%-13s %-5s %-13s %-16s %-16s %-8s %-8s\n",
                "Vehicle No", "Slot", "Type", "Entry", "Exit", "Minutes", "Fee");
        for (i = 0; i < recCount; i++) {
            formatTime(recs[i].entryTime, entryText, sizeof(entryText));
            formatTime(recs[i].exitTime, exitText, sizeof(exitText));
            fprintf(out, "%-13s %-5d %-13s %-16s %-16s %-8u %-8.2f\n",
                    recs[i].vehicleNumber, recs[i].slotNumber,
                    typeName(recs[i].type), entryText, exitText,
                    recs[i].duration, recs[i].fee);
        }
    }
    fprintf(out, "================================================\n");
}

/* Shows the report on the screen and also saves it to parking_report.txt */
void generateReport(const ParkingSlot *slots, int slotCount,
                    const ParkingRecord *recs, int recCount)
{
    FILE *fp;

    writeReport(stdout, slots, slotCount, recs, recCount);

    fp = fopen(REPORT_FILE, "w");
    if (fp == NULL) {
        printf("Error: could not write %s\n", REPORT_FILE);
        return;
    }
    writeReport(fp, slots, slotCount, recs, recCount);
    fclose(fp);
    printf("Report also saved to %s\n", REPORT_FILE);
}

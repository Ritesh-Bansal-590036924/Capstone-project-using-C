/*
 * main.c
 * Parking Slot Management System
 * Starts the program, shows the menu and calls the other modules.
 */

#include <stdio.h>
#include <stdlib.h>
#include "parking.h"
#include "utilities.h"

static void showMenu(void)
{
    printf("\n");
    printLine('=', 40);
    printf("   PARKING SLOT MANAGEMENT SYSTEM\n");
    printLine('=', 40);
    printf(" 1. Display slots\n");
    printf(" 2. Park vehicle\n");
    printf(" 3. Remove vehicle\n");
    printf(" 4. Search vehicle\n");
    printf(" 5. Calculate fee\n");
    printf(" 6. Display occupied slots\n");
    printf(" 7. Display vacant slots\n");
    printf(" 8. Generate report\n");
    printf(" 9. Display dashboard\n");
    printf("10. Save and load records\n");
    printf("11. Exit\n");
    printLine('-', 40);
}

/* Loads slots and records from the files. Returns 1 if the slots were loaded. */
static int loadAll(ParkingSlot **slots, int *totalSlots)
{
    int result;

    result = loadSlots(slots, totalSlots);
    if (result == 0) {
        printf("No saved slots file found.\n");
        return 0;
    }
    if (result < 0) {
        printf("slots.txt is damaged. Nothing was loaded.\n");
        return 0;
    }
    printf("Loaded %d slots from slots.txt.\n", *totalSlots);

    result = loadRecords();
    if (result == 1) {
        printf("Loaded %d records from parking_records.txt.\n", recordCount);
    } else if (result == 0) {
        printf("No saved records file found. Starting with no records.\n");
    } else {
        printf("parking_records.txt is damaged. Records were not loaded.\n");
    }
    return 1;
}

/* Menu option 10 */
static void saveAndLoadMenu(ParkingSlot **slots, int *totalSlots)
{
    int choice;

    choice = readInt("1 = Save, 2 = Load, 3 = Back : ", 1, 3);

    if (choice == 1) {
        if (saveSlots(*slots, *totalSlots) && saveRecords()) {
            printf("Data saved to slots.txt and parking_records.txt.\n");
        }
    } else if (choice == 2) {
        loadAll(slots, totalSlots);
    }
}

int main(void)
{
    ParkingSlot *slots = NULL;
    int totalSlots = 0;
    int choice;

    if (!initRecords()) {
        printf("Not enough memory to start.\n");
        return 1;
    }

    /* Use saved data if it exists, otherwise start a new lot */
    if (!loadAll(&slots, &totalSlots)) {
        totalSlots = readInt("Enter number of parking slots (1-100): ", 1, MAX_SLOTS);
        slots = (ParkingSlot *)calloc(totalSlots, sizeof(ParkingSlot));
        if (slots == NULL) {
            printf("Not enough memory to start.\n");
            freeRecords();
            return 1;
        }
        initializeSlots(slots, totalSlots);
        printf("New parking lot created with %d slots.\n", totalSlots);
    }

    do {
        showMenu();
        choice = readInt("Enter your choice (1-11): ", 1, 11);

        switch (choice) {
        case 1:
            displaySlots(slots, totalSlots);
            break;
        case 2:
            parkVehicle(slots, totalSlots);
            break;
        case 3:
            removeVehicle(slots, totalSlots);
            break;
        case 4:
            searchVehicleMenu(slots, totalSlots);
            break;
        case 5:
            calculateFeeMenu();
            break;
        case 6:
            displayOccupiedSlots(slots, totalSlots);
            break;
        case 7:
            displayVacantSlots(slots, totalSlots);
            break;
        case 8:
            generateReport(slots, totalSlots, records, recordCount);
            break;
        case 9:
            displayParkingDashboard(slots, totalSlots, records, recordCount);
            break;
        case 10:
            saveAndLoadMenu(&slots, &totalSlots);
            break;
        case 11:
            if (saveSlots(slots, totalSlots) && saveRecords()) {
                printf("Data saved. ");
            }
            printf("Goodbye!\n");
            break;
        }
    } while (choice != 11);

    free(slots);
    slots = NULL;
    freeRecords();
    return 0;
}

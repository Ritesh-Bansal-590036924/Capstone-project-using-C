/*
 * vehicles.c
 * Slot handling: set up slots, park a vehicle, remove a vehicle.
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "parking.h"
#include "utilities.h"

/* Gives every slot a number and marks it vacant */
void initializeSlots(ParkingSlot *slots, int count)
{
    ParkingSlot *p;
    int number = 1;

    for (p = slots; p < slots + count; p++) {
        p->slotNumber = number++;
        p->occupied = 0;
        p->vehicleNumber[0] = '\0';
        p->ownerName[0] = '\0';
        p->vehicleType[0] = '\0';
        p->entryTime = 0;
    }
}

/* Returns the position of the first vacant slot, or -1 if the lot is full */
int allocateSlot(ParkingSlot *slots, int count)
{
    ParkingSlot *p;

    for (p = slots; p < slots + count; p++) {
        if (!p->occupied) {
            return (int)(p - slots);
        }
    }
    return -1;
}

/* Makes the slot with this slot number (1 to count) vacant again */
void releaseSlot(ParkingSlot *slots, int count, int slot)
{
    ParkingSlot *p;

    if (slot < 1 || slot > count) {
        return;
    }
    p = slots + (slot - 1);
    p->occupied = 0;
    p->vehicleNumber[0] = '\0';
    p->ownerName[0] = '\0';
    p->vehicleType[0] = '\0';
    p->entryTime = 0;
}

/* Turns "Two-Wheeler" / "Four-Wheeler" into the enum value */
int getTypeCode(const char *typeName)
{
    if (strcmp(typeName, "Two-Wheeler") == 0) {
        return TWO_WHEELER;
    }
    return FOUR_WHEELER;
}

/* Menu option 2: allocate a slot and record the entry */
void parkVehicle(ParkingSlot *slots, int count)
{
    char vehicleNumber[20];
    char ownerName[50];
    char timeText[30];
    int index;
    int typeChoice;
    ParkingSlot *slot;

    index = allocateSlot(slots, count);
    if (index == -1) {
        printf("Sorry, the parking lot is full.\n");
        return;
    }

    readString("Enter vehicle number: ", vehicleNumber, sizeof(vehicleNumber));
    toUpperCase(vehicleNumber);

    if (searchVehicle(slots, count, vehicleNumber) != -1) {
        printf("Vehicle %s is already parked.\n", vehicleNumber);
        return;
    }

    readString("Enter owner name: ", ownerName, sizeof(ownerName));
    typeChoice = readInt("Vehicle type (1 = Two-Wheeler, 2 = Four-Wheeler): ", 1, 2);

    slot = slots + index;
    slot->occupied = 1;
    strcpy(slot->vehicleNumber, vehicleNumber);
    strcpy(slot->ownerName, ownerName);
    if (typeChoice == 1) {
        strcpy(slot->vehicleType, "Two-Wheeler");
    } else {
        strcpy(slot->vehicleType, "Four-Wheeler");
    }
    slot->entryTime = time(NULL);

    formatTime(slot->entryTime, timeText, sizeof(timeText));
    printf("Vehicle %s parked in slot %d at %s.\n",
           slot->vehicleNumber, slot->slotNumber, timeText);
}

/* Menu option 3: record the exit, charge the fee, free the slot */
void removeVehicle(ParkingSlot *slots, int count)
{
    int slotNumber;
    int minutes;
    ParkingSlot *slot;
    ParkingRecord record;
    char entryText[30];
    char exitText[30];

    slotNumber = readInt("Enter slot number to free: ", 1, count);
    slot = slots + (slotNumber - 1);

    if (!slot->occupied) {
        printf("Slot %d is already vacant.\n", slotNumber);
        return;
    }

    /* Normally the real clock is used. For testing or a demo you can type the
       number of minutes the vehicle stayed instead. */
    minutes = readInt("Minutes parked (0 = use the system clock): ", 0, 525600);
    if (minutes == 0) {
        record.exitTime = time(NULL);
    } else {
        record.exitTime = slot->entryTime + (time_t)minutes * 60;
    }
    if (record.exitTime < slot->entryTime) {
        record.exitTime = slot->entryTime;
    }

    /* build the record */
    strcpy(record.vehicleNumber, slot->vehicleNumber);
    record.slotNumber = slot->slotNumber;
    record.type = (VehicleType)getTypeCode(slot->vehicleType);
    record.entryTime = slot->entryTime;
    record.duration = (unsigned int)((record.exitTime - slot->entryTime) / 60);
    record.fee = calculateFee((int)record.duration, record.type);

    /* save the record first, so nothing is lost if memory runs out */
    if (!addRecord(&record)) {
        printf("Out of memory. The vehicle was not removed.\n");
        return;
    }

    formatTime(record.entryTime, entryText, sizeof(entryText));
    formatTime(record.exitTime, exitText, sizeof(exitText));
    printf("\n--- Parking Bill ---\n");
    printf("Vehicle   : %s\n", record.vehicleNumber);
    printf("Slot      : %d\n", record.slotNumber);
    printf("Entry     : %s\n", entryText);
    printf("Exit      : %s\n", exitText);
    printf("Duration  : %u minute(s)\n", record.duration);
    printf("Fee       : Rs. %.2f\n", record.fee);

    releaseSlot(slots, count, slotNumber);
    printf("Slot %d is now vacant.\n", slotNumber);
}

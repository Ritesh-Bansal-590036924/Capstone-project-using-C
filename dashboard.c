/*
 * dashboard.c
 * One-screen summary of the parking lot (menu option 9).
 */

#include <stdio.h>
#include "parking.h"
#include "utilities.h"

void displayParkingDashboard(const ParkingSlot *slots, int slotCount,
                             const ParkingRecord *recs, int recCount)
{
    const ParkingSlot *p;
    int i;
    int occupied = 0;
    int vacant;
    int twoWheelers = 0;
    int fourWheelers = 0;
    float revenue = 0.0f;
    float percent = 0.0f;

    /* count the vehicles that are parked right now */
    for (p = slots; p < slots + slotCount; p++) {
        if (p->occupied) {
            occupied++;
            if (getTypeCode(p->vehicleType) == TWO_WHEELER) {
                twoWheelers++;
            } else {
                fourWheelers++;
            }
        }
    }

    /* add up the money from finished parkings */
    for (i = 0; i < recCount; i++) {
        revenue += recs[i].fee;
    }

    vacant = slotCount - occupied;
    if (slotCount > 0) {                       /* never divide by zero */
        percent = (float)occupied * 100.0f / (float)slotCount;
    }

    printf("\n");
    printLine('=', 42);
    printf("            PARKING DASHBOARD\n");
    printLine('=', 42);
    printf("Total slots      : %d\n", slotCount);
    printf("Occupied slots   : %d\n", occupied);
    printf("Vacant slots     : %d\n", vacant);
    printf("Occupancy        : %.1f%%\n", percent);
    displayProgressBar("Occupancy", occupied, slotCount);
    printf("Two-wheelers     : %d\n", twoWheelers);
    printf("Four-wheelers    : %d\n", fourWheelers);
    printf("Total revenue    : Rs. %.2f\n", revenue);
    printLine('=', 42);
}

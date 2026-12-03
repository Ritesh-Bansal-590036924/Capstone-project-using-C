/*
 * billing.c
 * Parking fee calculation.
 */

#include <stdio.h>
#include "parking.h"
#include "utilities.h"

/* Rate in Rs. per started hour. Index 0 = two-wheeler, 1 = four-wheeler.
   Change the numbers here if the rates change. */
static const float feeTable[2] = { 10.0f, 20.0f };

/*
 * duration    : parked time in minutes
 * vehicleType : TWO_WHEELER or FOUR_WHEELER
 * Every started hour is charged, and the minimum charge is 1 hour.
 */
float calculateFee(int duration, int vehicleType)
{
    int hours;

    if (duration < 0 || (vehicleType != TWO_WHEELER && vehicleType != FOUR_WHEELER)) {
        return 0.0f;
    }

    hours = (duration + 59) / 60;     /* round up to whole hours */
    if (hours < 1) {
        hours = 1;                    /* minimum charge */
    }
    return hours * feeTable[vehicleType];
}

/* Menu option 5: ask for a vehicle type and a duration, show the fee */
void calculateFeeMenu(void)
{
    int typeChoice;
    int minutes;
    float hours;

    typeChoice = readInt("Vehicle type (1 = Two-Wheeler, 2 = Four-Wheeler): ", 1, 2);

    do {
        hours = readFloat("Enter duration in hours (for example 2.5): ", 0.01f);
        if (hours > 8760.0f) {
            printf("Duration is too large (maximum 8760 hours).\n");
        }
    } while (hours > 8760.0f);

    minutes = (int)(hours * 60 + 0.5f);
    printf("Fee for %.2f hour(s): Rs. %.2f\n",
           hours, calculateFee(minutes, typeChoice - 1));
}

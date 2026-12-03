/*
 * parking.h
 * Shared definitions for the Parking Slot Management System.
 * Every .c file includes this header.
 */

#ifndef PARKING_H
#define PARKING_H

#include <time.h>

#define MAX_SLOTS 100          /* largest lot the user may create        */
#define INITIAL_RECORDS 5      /* starting size of the records array     */

/* Vehicle type: used to pick the parking rate */
typedef enum {
    TWO_WHEELER = 0,
    FOUR_WHEELER = 1
} VehicleType;

/* One parking slot */
typedef struct {
    int slotNumber;            /* 1, 2, 3, ...                           */
    unsigned occupied : 1;     /* bit-field: 1 = occupied, 0 = vacant    */
    char vehicleNumber[20];
    char ownerName[50];
    char vehicleType[20];      /* "Two-Wheeler" or "Four-Wheeler"        */
    time_t entryTime;          /* when the vehicle came in               */
} ParkingSlot;

/* One finished parking (created when a vehicle leaves) */
typedef struct {
    char vehicleNumber[20];
    int slotNumber;
    VehicleType type;
    time_t entryTime;
    time_t exitTime;
    unsigned int duration;     /* parked time in minutes                 */
    float fee;                 /* amount charged in Rs.                  */
} ParkingRecord;

/* The records array grows with realloc. It is defined in file_handler.c */
extern ParkingRecord *records;
extern int recordCount;
extern int recordCapacity;

/* ---------- vehicles.c ---------- */
void initializeSlots(ParkingSlot *slots, int count);
int allocateSlot(ParkingSlot *slots, int count);
void releaseSlot(ParkingSlot *slots, int count, int slot);
void parkVehicle(ParkingSlot *slots, int count);
void removeVehicle(ParkingSlot *slots, int count);
int getTypeCode(const char *typeName);

/* ---------- billing.c ---------- */
float calculateFee(int duration, int vehicleType);
void calculateFeeMenu(void);

/* ---------- reports.c ---------- */
int searchVehicle(const ParkingSlot *slots, int count, const char *vehicleNumber);
void searchVehicleMenu(const ParkingSlot *slots, int count);
void displaySlots(const ParkingSlot *slots, int count);
void displayOccupiedSlots(const ParkingSlot *slots, int count);
void displayVacantSlots(const ParkingSlot *slots, int count);
void generateReport(const ParkingSlot *slots, int slotCount,
                    const ParkingRecord *recs, int recCount);

/* ---------- dashboard.c ---------- */
void displayParkingDashboard(const ParkingSlot *slots, int slotCount,
                             const ParkingRecord *recs, int recCount);

/* ---------- file_handler.c ---------- */
int initRecords(void);
int addRecord(const ParkingRecord *record);
void freeRecords(void);
int saveSlots(const ParkingSlot *slots, int count);
int loadSlots(ParkingSlot **slots, int *count);
int saveRecords(void);
int loadRecords(void);

#endif

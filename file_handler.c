/*
 * file_handler.c
 * Memory for the records array, and saving / loading the data files.
 *
 * File formats (fields are separated by '|'):
 *   slots.txt            first line = number of slots, then one line per slot
 *                        slotNumber|occupied|vehicleNumber|owner|type|entryTime
 *                        (a vacant slot is written as  3|0|-|-|-|0 )
 *   parking_records.txt  first line = number of records, then one line each
 *                        vehicleNumber|slot|type|entryTime|exitTime|minutes|fee
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parking.h"

#define SLOTS_FILE "slots.txt"
#define RECORDS_FILE "parking_records.txt"
#define MAX_RECORDS_IN_FILE 100000

/* the records array (declared extern in parking.h) */
ParkingRecord *records = NULL;
int recordCount = 0;
int recordCapacity = 0;

/* ---------- records array in memory ---------- */

/* Creates the records array. Returns 1 on success, 0 if memory ran out */
int initRecords(void)
{
    records = (ParkingRecord *)malloc(INITIAL_RECORDS * sizeof(ParkingRecord));
    if (records == NULL) {
        recordCount = 0;
        recordCapacity = 0;
        return 0;
    }
    recordCount = 0;
    recordCapacity = INITIAL_RECORDS;
    return 1;
}

/* Adds one record. When the array is full it becomes twice as big. */
int addRecord(const ParkingRecord *record)
{
    ParkingRecord *bigger;

    if (recordCount == recordCapacity) {
        /* use a temporary pointer, so the old array is not lost if realloc fails */
        bigger = (ParkingRecord *)realloc(records,
                                          recordCapacity * 2 * sizeof(ParkingRecord));
        if (bigger == NULL) {
            return 0;
        }
        records = bigger;
        recordCapacity = recordCapacity * 2;
    }
    records[recordCount] = *record;
    recordCount++;
    return 1;
}

void freeRecords(void)
{
    free(records);
    records = NULL;
    recordCount = 0;
    recordCapacity = 0;
}

/* ---------- slots file ---------- */

/* Returns 1 if saved, 0 if the file could not be written */
int saveSlots(const ParkingSlot *slots, int count)
{
    FILE *fp;
    const ParkingSlot *p;

    fp = fopen(SLOTS_FILE, "w");
    if (fp == NULL) {
        printf("Error: could not write %s\n", SLOTS_FILE);
        return 0;
    }

    fprintf(fp, "%d\n", count);
    for (p = slots; p < slots + count; p++) {
        if (p->occupied) {
            fprintf(fp, "%d|1|%s|%s|%s|%ld\n", p->slotNumber, p->vehicleNumber,
                    p->ownerName, p->vehicleType, (long)p->entryTime);
        } else {
            fprintf(fp, "%d|0|-|-|-|0\n", p->slotNumber);
        }
    }

    fclose(fp);
    return 1;
}

/*
 * Loads the slots. The old slots are replaced only if the whole file is good.
 * Returns:  1 = loaded,  0 = file not found,  -1 = file is damaged
 */
int loadSlots(ParkingSlot **slots, int *count)
{
    FILE *fp;
    ParkingSlot *temp;
    int n;
    int i;
    int number;
    int occupied;
    long entry;
    char vehicle[20];
    char owner[50];
    char type[20];

    fp = fopen(SLOTS_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    if (fscanf(fp, "%d", &n) != 1 || n < 1 || n > MAX_SLOTS) {
        fclose(fp);
        return -1;
    }

    temp = (ParkingSlot *)calloc(n, sizeof(ParkingSlot));
    if (temp == NULL) {
        fclose(fp);
        return -1;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(fp, " %d|%d|%19[^|]|%49[^|]|%19[^|]|%ld",
                   &number, &occupied, vehicle, owner, type, &entry) != 6
            || number != i + 1
            || (occupied != 0 && occupied != 1)) {
            free(temp);
            fclose(fp);
            return -1;
        }
        temp[i].slotNumber = number;
        temp[i].occupied = occupied;
        if (occupied) {
            strcpy(temp[i].vehicleNumber, vehicle);
            strcpy(temp[i].ownerName, owner);
            strcpy(temp[i].vehicleType, type);
            temp[i].entryTime = (time_t)entry;
        }
    }
    fclose(fp);

    free(*slots);          /* throw away the old slots */
    *slots = temp;
    *count = n;
    return 1;
}

/* ---------- records file ---------- */

/* Returns 1 if saved, 0 if the file could not be written */
int saveRecords(void)
{
    FILE *fp;
    int i;

    fp = fopen(RECORDS_FILE, "w");
    if (fp == NULL) {
        printf("Error: could not write %s\n", RECORDS_FILE);
        return 0;
    }

    fprintf(fp, "%d\n", recordCount);
    for (i = 0; i < recordCount; i++) {
        fprintf(fp, "%s|%d|%d|%ld|%ld|%u|%.2f\n",
                records[i].vehicleNumber, records[i].slotNumber,
                (int)records[i].type, (long)records[i].entryTime,
                (long)records[i].exitTime, records[i].duration, records[i].fee);
    }

    fclose(fp);
    return 1;
}

/*
 * Loads the records. The old records are replaced only if the whole file is good.
 * Returns:  1 = loaded,  0 = file not found,  -1 = file is damaged
 */
int loadRecords(void)
{
    FILE *fp;
    ParkingRecord *temp;
    int n;
    int i;
    int capacity;
    int slotNo;
    int type;
    long entry;
    long exitTime;
    unsigned int minutes;
    float fee;
    char vehicle[20];

    fp = fopen(RECORDS_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    if (fscanf(fp, "%d", &n) != 1 || n < 0 || n > MAX_RECORDS_IN_FILE) {
        fclose(fp);
        return -1;
    }

    capacity = (n > INITIAL_RECORDS) ? n : INITIAL_RECORDS;
    temp = (ParkingRecord *)malloc(capacity * sizeof(ParkingRecord));
    if (temp == NULL) {
        fclose(fp);
        return -1;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(fp, " %19[^|]|%d|%d|%ld|%ld|%u|%f",
                   vehicle, &slotNo, &type, &entry, &exitTime, &minutes, &fee) != 7
            || (type != TWO_WHEELER && type != FOUR_WHEELER)) {
            free(temp);
            fclose(fp);
            return -1;
        }
        strcpy(temp[i].vehicleNumber, vehicle);
        temp[i].slotNumber = slotNo;
        temp[i].type = (VehicleType)type;
        temp[i].entryTime = (time_t)entry;
        temp[i].exitTime = (time_t)exitTime;
        temp[i].duration = minutes;
        temp[i].fee = fee;
    }
    fclose(fp);

    free(records);         /* throw away the old records */
    records = temp;
    recordCount = n;
    recordCapacity = capacity;
    return 1;
}

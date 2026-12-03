# Parking Slot Management System

A menu-driven Parking Slot Management System developed in C.

## Features

- Park and remove vehicles
- Automatic vacant slot allocation
- Search vehicles by vehicle number
- Display occupied and vacant slots
- Parking fee calculation
- Parking dashboard
- Save and load parking records
- File handling for persistent storage
- Input validation

## Build and Run

Using Make:

    make
    ./parking

Without Make:

    gcc -std=c99 -Wall -c utilities.c
    ar rcs libutilities.a utilities.o
    gcc -std=c99 -Wall main.c vehicles.c billing.c reports.c dashboard.c file_handler.c -L. -lutilities -o parking
    ./parking

## Team

**Team Tech Titans**

- Ritesh Bansal
- Aryan Pathak

## Technologies and C Concepts

C programming, structures, enums, bit-fields, pointers, dynamic memory allocation, file handling, modular programming and static libraries.

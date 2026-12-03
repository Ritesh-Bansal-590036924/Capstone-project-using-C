# Parking Slot Management System

## Problem Statement

Manual parking management can make it difficult to track available slots, vehicle entry and exit, parking duration, and parking charges. The Parking Slot Management System is a menu-driven console application developed in C to manage these operations efficiently.

The system automatically allocates vacant slots, stores vehicle details, records entry and exit time, calculates parking fees, searches vehicles, displays parking status, generates reports, and saves data in text files so that it can be loaded again after restarting the program.

## Team Details

**Team Name:** Tech Titans  
**Batch:** 16

### Team Members

- Ritesh Bansal - 590036924
- Aryan Pathak - 590033176

## Objectives

- Manage parking slots through a console-based program.
- Allocate vacant slots to incoming vehicles.
- Record vehicle entry and exit details.
- Calculate parking fees according to parking duration and vehicle type.
- Search for currently parked vehicles.
- Display occupied and vacant slots.
- Save and load parking data using files.

## Key Features

- Automatic vacant slot allocation
- Vehicle entry and exit management
- Duplicate vehicle detection
- Two-wheeler and four-wheeler support
- Parking fee calculation
- Vehicle search
- Occupied and vacant slot display
- Parking dashboard
- Parking and revenue report
- Input validation
- Persistent storage using text files

## Algorithm

### Parking a Vehicle

1. Search for the first vacant parking slot.
2. If no slot is available, display a parking-full message.
3. Read the vehicle number.
4. Check whether the vehicle is already parked.
5. Read the owner's name and vehicle type.
6. Store the vehicle information in the vacant slot.
7. Record the current entry time.
8. Mark the slot as occupied.

### Removing a Vehicle

1. Read the parking slot number.
2. Check whether the slot is occupied.
3. Determine the parking duration.
4. Calculate the parking fee.
5. Store the completed parking record.
6. Release the parking slot.
7. Mark the slot as vacant.

### Fee Calculation

Billed hours are calculated using:

    hours = (minutes + 59) / 60

Every started hour is charged and the minimum charge is one hour.

- Two-Wheeler: Rs. 10 per started hour
- Four-Wheeler: Rs. 20 per started hour

## C Programming Concepts Used

- Structures and typedef
- Enum
- Bit-fields
- Arrays and strings
- Functions
- Pointers and pointer arithmetic
- Dynamic memory allocation
  - malloc()
  - calloc()
  - realloc()
  - free()
- File handling
  - fopen()
  - fprintf()
  - fscanf()
  - fclose()
- static
- extern
- const
- Header files
- Modular programming
- Static library

## Compilation and Execution

### Using Make

    make
    ./parking

### Manual Compilation

    gcc -std=c99 -Wall -c utilities.c -o utilities.o
    ar rcs libutilities.a utilities.o
    gcc -std=c99 -Wall main.c vehicles.c billing.c reports.c dashboard.c file_handler.c -L. -lutilities -o parking
    ./parking

## Sample Test Cases

| Test Case | Input / Condition | Expected Output | Actual Output |
|---|---|---|---|
| Create parking lot | 5 slots | 5 vacant slots created | 5 vacant slots created |
| Park two-wheeler | Valid vehicle details | First vacant slot allocated | Slot allocated successfully |
| Park four-wheeler | Valid vehicle details | Next vacant slot allocated | Slot allocated successfully |
| Duplicate vehicle | Same vehicle number entered twice | Duplicate entry rejected | Duplicate entry rejected |
| Search vehicle | Existing vehicle number | Vehicle details displayed | Vehicle details displayed |
| Remove two-wheeler | 61 minutes | Rs. 20 fee and slot released | Rs. 20 fee and slot released |
| Remove four-wheeler | 1440 minutes | Rs. 480 fee and slot released | Rs. 480 fee and slot released |
| Invalid menu input | Number outside 1-11 | Input rejected | Input rejected |
| Save and restart | Exit and run program again | Previous records loaded | Previous records loaded |

## Data Files

The program creates the following files while running:

- `slots.txt` - stores the current parking slot information
- `parking_records.txt` - stores completed parking records
- `parking_report.txt` - stores the generated parking and revenue report

## Project Modules

| File | Purpose |
|---|---|
| `main.c` | Program startup, menu and module integration |
| `vehicles.c` | Parking, removing and slot management |
| `billing.c` | Parking fee calculation |
| `reports.c` | Vehicle search, slot lists and reports |
| `dashboard.c` | Parking dashboard |
| `file_handler.c` | Saving/loading data and record memory |
| `parking.h` | Shared structures, enum and function prototypes |
| `utilities.c` | Input validation and helper functions |
| `utilities.h` | Utility function declarations |

## Conclusion

The Parking Slot Management System demonstrates the practical use of C programming concepts in a real-world application. It manages parking slots, vehicle entry and exit, billing, searching, reporting and persistent data storage using a modular program structure.

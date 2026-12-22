# Smart Parking and Vehicle Management System (C Mini-Project)

**Course:** C Programming (U25RCSG01) — Assignment 2  
**Project No:** 14  

## Problem Statement
A menu-driven console application in C to register vehicles, allocate type-specific parking slots (Bike, Car, EV), monitor live vacant spaces, calculate duration-based parking fees (supporting prepaid pass holders), and persist entry/exit records using file handling.

## Key Features
- **Typed Slot Zoning:** Dedicated slots for Bikes (1–6), Cars (7–16), and EVs (17–20).
- **Dual Identification (Union):** Supports standard Registration Numbers and Monthly Pass IDs.
- **Persistent File Storage:** Automatically saves and loads parking records from `parking_records.txt`.
- **Multi-File Architecture:** Uses `extern` across `entry_module.c` and `exit_module.c`.

## C Concepts Implemented
- Arrays (`slots[MAX_SLOTS]`, `records[MAX_RECORDS]`)
- Functions (Modular design across 2 `.c` files)
- Pointers (Pass-by-reference for structs and arrays)
- Structures (`Vehicle`, `ParkingSlot`, `ParkingRecord`)
- Union (`VehicleID` with active tag indicator)
- File Handling (`FILE *`, `fopen`, `fprintf`, `fscanf`, `fclose`)
- Storage Classes (`auto`, `register`, `static`, `extern`)

## How to Compile & Run
```bash
gcc main.c entry_module.c exit_module.c -o smart_parking
./smart_parking

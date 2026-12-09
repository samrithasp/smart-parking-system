# Smart Parking and Vehicle Management System

A menu-driven C program that registers vehicles, allocates parking slots, calculates parking fees on exit, and generates entry, exit, payment and revenue reports.

**Full project (all modules):** https://www.onlinegdb.com/fork/YD4mxSDDww

## My Module: Module 1 - Vehicle Registration and Entry

**Student:** Samritha SP

**Files in this repository**

| File | Purpose |
|---|---|
| `vehicle.c` | Module 1 source code |
| `parking.h` | Shared header with the structures, union, enums and function prototypes used by all modules |

## What this module does

- Registers a vehicle, identified either by registration number or by a parking pass ID.
- Checks that the vehicle is not already parked.
- Requests a slot from the slot module and creates the parking record.
- Writes each entry record to `entry_log.txt`.
- Lets the user search for a currently parked vehicle.
- Demonstrates how a union shares memory between its members.

## Functions

| Function | Description |
|---|---|
| `idToString()` | Converts the active union member into a printable ID string |
| `registerVehicle()` | Reads vehicle details from the user and fills a `Vehicle` through a pointer |
| `findActiveRecord()` | Returns a pointer to the active record of a vehicle, or `NULL` |
| `vehicleEntry()` | Registers the vehicle, allocates a slot and saves the entry record to file |
| `searchVehicle()` | Finds a parked vehicle by registration number or `PASS<id>` |
| `showUnionDemo()` | Shows that the union members share the same memory |

## C concepts used

- **Structures:** `Vehicle` and `ParkingRecord` group related vehicle data.
- **Union with type indicator:** `VehicleId` stores either `regNo` or `passId` in the same memory, and `idType` records which one is active.
- **Pointers:** vehicle and record data is passed and returned by pointer.
- **`static` storage class:** `totalEntries` in `vehicleEntry()` keeps its value between calls.
- **File pointers:** `fopen`, `fprintf` and `fclose` append entry records to `entry_log.txt`.

## How to build the full project

```
gcc *.c -o parking
./parking
```

This needs all six files (`main.c`, `slot.c`, `vehicle.c`, `billing.c`, `report.c`, `parking.h`), which are in the full project link above.

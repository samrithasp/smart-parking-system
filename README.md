# Smart Parking and Vehicle Management System

A menu-driven C application developed using C to manage vehicle registration, parking slot allocation, vehicle exit, fee calculation, payment processing and revenue reports.

**Project Link:** https://www.onlinegdb.com/fork/YD4mxSDDww

## Team Members and Module Allocation

| Module | Description | Student |
|---|---|---|
| Module 1 | Vehicle Registration and Entry | Samritha SP |
| Module 2 | Slot Management and Main Menu | Sasmita |
| Module 3 | Vehicle Exit, Billing and Payment | Sakthi Eswaran |
| Module 4 | Reports and Revenue Management | Sabarish |

---

# Module 1 - Vehicle Registration and Entry

**Student:** Samritha SP

## Files in this repository

| File | Purpose |
|---|---|
| `vehicle.c` | Module 1 source code |
| `parking.h` | Shared header containing structures, union, enums and function prototypes |

## What this module does

- Registers a vehicle using its registration number or parking pass ID.
- Checks whether the vehicle is already parked.
- Requests a parking slot from the slot management module.
- Creates a parking record for the registered vehicle.
- Writes vehicle entry details to `entry_log.txt`.
- Allows users to search for currently parked vehicles.
- Demonstrates how a union shares memory between its members.

## Functions

| Function | Description |
|---|---|
| `idToString()` | Converts the active union member into a printable ID string. |
| `registerVehicle()` | Reads vehicle details from the user and fills a Vehicle structure through a pointer. |
| `findActiveRecord()` | Returns a pointer to the active parking record of a vehicle or NULL. |
| `vehicleEntry()` | Registers the vehicle, allocates a slot and saves the entry record. |
| `searchVehicle()` | Searches for a currently parked vehicle. |
| `showUnionDemo()` | Demonstrates the working of the union. |

---

# Module 2 - Slot Management and Main Menu

**Student:** Sasmita S

## Files in this repository

| File | Purpose |
|---|---|
| `slot.c` | Handles parking slot allocation and management. |
| `main.c` | Controls the main menu and program execution. |
| `parking.h` | Shared header file used by all modules. |

## What this module does

- Initializes parking slots for different vehicle categories.
- Allocates suitable parking slots to incoming vehicles.
- Checks the availability of parking spaces.
- Assigns larger slots when the preferred vehicle-specific slots are full.
- Releases occupied slots when vehicles exit.
- Displays occupied and vacant parking spaces.
- Counts the total number of available parking slots.
- Provides the main menu to access all project operations.
- Connects the different modules into one complete application.

## Functions

| Function | Description |
|---|---|
| `initSlots()` | Initializes all parking slots and sets their initial availability. |
| `allocateSlot()` | Finds and allocates a suitable parking slot for a vehicle. |
| `releaseSlot()` | Frees an occupied parking slot when a vehicle exits. |
| `countVacant()` | Counts the number of currently available parking spaces. |
| `showSlots()` | Displays the parking slot details and their availability. |
| `main()` | Displays the menu and controls the execution of the program. |

---

# Module 3 - Vehicle Exit, Billing and Payment

**Student:** Sakthi Eswaran

## Files in this repository

| File | Purpose |
|---|---|
| `billing.c` | Handles vehicle exit, fee calculation and payment processing. |
| `parking.h` | Shared header file containing common structures and function prototypes. |

## What this module does

- Processes vehicle exit requests.
- Identifies the vehicle using its parking record.
- Calculates the total parking duration.
- Calculates parking charges based on the vehicle category and parking duration.
- Applies a free parking grace period.
- Ensures that the parking fee does not exceed the daily maximum limit.
- Generates a payment receipt after calculating the fee.
- Saves vehicle exit and payment details in log files.
- Allows administrators to modify parking rates and settings.

## Functions

| Function | Description |
|---|---|
| `calculateParkingFee()` | Calculates the parking fee based on parking duration, vehicle type and applicable rates. |
| `vehicleExit()` | Processes vehicle exit and initiates the billing process. |
| `saveExitAndPayment()` | Saves vehicle exit and payment details into their respective files. |
| `printReceipt()` | Displays the parking fee and payment receipt. |
| `updateSettings()` | Allows administrators to modify parking rates, daily caps and free parking duration. |

---

# Module 4 - Reports and Revenue Management

**Student:** Sabarish

## Files in this repository

| File | Purpose |
|---|---|
| `report.c` | Handles parking reports and revenue calculations. |
| `parking.h` | Shared header file containing common structures and function prototypes. |

## What this module does

- Initializes the required log files.
- Displays details of all currently parked vehicles.
- Generates reports containing vehicle entry records.
- Displays vehicle exit records.
- Generates payment reports.
- Maintains parking transaction information.
- Calculates the total revenue collected from parking fees.
- Helps administrators monitor parking activities and transactions.

## Functions

| Function | Description |
|---|---|
| `initLogFiles()` | Creates or initializes the required log files. |
| `showActiveVehicles()` | Displays the details of vehicles currently parked. |
| `showEntryReport()` | Displays vehicle entry records from the entry log. |
| `showExitReport()` | Displays vehicle exit records from the exit log. |
| `showPaymentReport()` | Displays payment and transaction records. |
| `revenueSummary()` | Calculates and displays the total revenue collected. |

---

# Shared Header File - parking.h

The `parking.h` file is used by all four modules to maintain consistency and enable communication between different parts of the program.

It contains:

- Structure definitions for storing vehicle and parking information.
- Union definitions for vehicle identification.
- Enumeration declarations for predefined categories.
- Function prototypes for accessing functions across modules.
- Shared declarations required by the program.

---

# C Programming Concepts Used

| Concept | Implementation |
|---|---|
| Structures | Stores vehicle and parking information. |
| Union | Stores alternative vehicle identification details. |
| Enumerations | Represents predefined vehicle categories. |
| Functions | Divides the project into four independent modules. |
| Pointers | Accesses and modifies records and structures. |
| Arrays | Stores parking slots and vehicle records. |
| Strings | Handles registration numbers and vehicle details. |
| Static | Used in vehicle entry operations. |
| Register | Used in slot allocation. |
| Auto | Used in parking fee calculations. |
| Extern | Shares global settings between modules. |
| File Handling | Stores entry, exit and payment records. |

---

# Unique Features

1. **Union-Based Vehicle Identification:** Identifies vehicles using either a registration number or parking pass ID.
2. **Overflow Slot Allocation:** Allocates a larger slot when the preferred slot category is full.
3. **Grace Period:** Provides free parking for a specified initial duration.
4. **Daily Parking Cap:** Limits the maximum parking fee charged per day.
5. **Admin Settings:** Allows changes to parking rates, free periods and daily limits.
6. **Automated Reports:** Maintains entry, exit and payment records for easy monitoring.

---

# How to Compile and Run

All source files and the shared header file should be placed in the same directory.

**Compilation:**

```bash
gcc *.c -o parking
```

**Execution on Linux/macOS:**

```bash
./parking
```

**Execution on Windows:**

```bash
parking.exe
```

---

# Main Menu Options

| Option | Operation |
|---|---|
| 1 | Vehicle Entry |
| 2 | Vehicle Exit with Fee and Receipt |
| 3 | Show Parking Slots and Vacant Spaces |
| 4 | Search Vehicle |
| 5 | List Parked Vehicles |
| 6 | Entry Report |
| 7 | Exit Report |
| 8 | Payment Report |
| 9 | Revenue Summary |
| 10 | Change Rates and Settings |
| 11 | Union Demonstration |
| 0 | Exit |

---

# Conclusion

The Smart Parking and Vehicle Management System demonstrates the practical application of C programming concepts in solving a real-world parking management problem.

By dividing the project into four modules, the system ensures organized development, modular programming and effective teamwork. Each module performs a specific responsibility while communicating with the others through shared structures, functions and header files.

The project provides an integrated solution for vehicle registration, parking allocation, billing, payment processing and revenue management.

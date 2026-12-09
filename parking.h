/* parking.h - shared declarations for the Smart Parking & Vehicle Management System */
#ifndef PARKING_H
#define PARKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SLOTS   20
#define MAX_RECORDS 200
#define PLATE_LEN   16

#define ENTRY_FILE   "entry_log.txt"
#define EXIT_FILE    "exit_log.txt"
#define PAYMENT_FILE "payments.txt"

/* vehicle types / slot types: 1 = Bike, 2 = Car, 3 = Truck */
enum { BIKE = 1, CAR = 2, TRUCK = 3 };
/* identification type indicator for the union */
enum { ID_REG = 1, ID_PASS = 2 };

/* UNION: a vehicle is identified EITHER by registration number OR by pass ID.
   Both share the same memory; Vehicle.idType tells which member is active. */
typedef union {
    char regNo[PLATE_LEN];
    int  passId;
} VehicleId;

/* STRUCTURE 1 */
typedef struct {
    VehicleId id;
    int       idType;      /* ID_REG or ID_PASS (type indicator) */
    int       type;        /* BIKE / CAR / TRUCK */
    char      owner[32];
} Vehicle;

/* STRUCTURE 2 */
typedef struct {
    int  slotNo;
    int  type;             /* which vehicle type this slot is built for */
    int  occupied;         /* 0 = vacant, 1 = occupied */
    char occupant[PLATE_LEN];
} ParkingSlot;

/* STRUCTURE 3 */
typedef struct {
    int     recordId;
    Vehicle vehicle;
    int     slotNo;
    time_t  entryTime;
    time_t  exitTime;
    double  hours;
    double  fee;
    int     active;        /* 1 = still parked */
} ParkingRecord;

/* ---- extern: shared parking settings (defined in main.c) ---- */
extern int    totalSlots;
extern int    graceMinutes;
extern double ratePerHour[4];
extern double dailyCap[4];

/* ---- utilities (main.c) ---- */
int  readInt(const char *prompt, int lo, int hi);
void readString(const char *prompt, char *out, size_t n);
void toUpperStr(char *s);
const char *typeName(int type);

/* ---- Module 1: vehicle.c ---- */
void idToString(const Vehicle *v, char *out, size_t n);
int  registerVehicle(Vehicle *v);
void vehicleEntry(ParkingSlot *slots, ParkingRecord *records, int *recordCount);
ParkingRecord *findActiveRecord(ParkingRecord *records, int count, const char *idStr);
void searchVehicle(ParkingRecord *records, int count);
void showUnionDemo(void);

/* ---- Module 2: slot.c ---- */
void initSlots(ParkingSlot *slots);
int  allocateSlot(ParkingSlot *slots, const Vehicle *v);
void releaseSlot(ParkingSlot *slots, int slotNo);
int  countVacant(const ParkingSlot *slots, int type);
void showSlots(const ParkingSlot *slots);

/* ---- Module 3: billing.c ---- */
double calculateParkingFee(ParkingRecord *r);
void vehicleExit(ParkingSlot *slots, ParkingRecord *records, int *recordCount);
void saveExitAndPayment(const ParkingRecord *r);
void printReceipt(const ParkingRecord *r);
void updateSettings(void);

/* ---- Module 4: report.c ---- */
void initLogFiles(void);
void showActiveVehicles(const ParkingRecord *records, int count);
void showEntryReport(void);
void showExitReport(void);
void showPaymentReport(void);
void revenueSummary(void);

#endif

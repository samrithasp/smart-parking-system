/* main.c - Smart Parking and Vehicle Management System
   Main menu + shared parking settings (extern variables defined here). */
#include "parking.h"

/* Shared parking settings: defined once here, used in other .c files via extern */
int    totalSlots   = MAX_SLOTS;
int    graceMinutes = 15;                       /* free parking period */
double ratePerHour[4] = {0.0, 10.0, 20.0, 40.0};   /* index = vehicle type */
double dailyCap[4]    = {0.0, 100.0, 250.0, 400.0};/* max charge per 24 h  */

const char *typeName(int type)
{
    switch (type) {
        case BIKE:  return "Bike";
        case CAR:   return "Car";
        case TRUCK: return "Truck";
        default:    return "Unknown";
    }
}

int readInt(const char *prompt, int lo, int hi)
{
    char buf[64];
    int v;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin))
            return lo;                       /* EOF: fall back to lowest value */
        if (sscanf(buf, "%d", &v) == 1 && v >= lo && v <= hi)
            return v;
        printf("  Invalid input. Enter a number from %d to %d.\n", lo, hi);
    }
}

void readString(const char *prompt, char *out, size_t n)
{
    char buf[128];
    size_t i;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) {
            snprintf(out, n, "NA");
            return;
        }
        buf[strcspn(buf, "\r\n")] = '\0';
        if (buf[0] == '\0') {
            printf("  Cannot be empty.\n");
            continue;
        }
        snprintf(out, n, "%s", buf);
        for (i = 0; out[i]; i++)             /* no spaces: keeps file records parseable */
            if (out[i] == ' ') out[i] = '_';
        return;
    }
}

void toUpperStr(char *s)
{
    for (; *s; s++) *s = (char)toupper((unsigned char)*s);
}

static void printMenu(void)
{
    printf("\n=========== SMART PARKING SYSTEM ===========\n");
    printf(" 1. Vehicle Entry (register + allocate slot)\n");
    printf(" 2. Vehicle Exit  (fee + receipt)\n");
    printf(" 3. Show Parking Slots / Vacant Spaces\n");
    printf(" 4. Search Vehicle\n");
    printf(" 5. List Currently Parked Vehicles\n");
    printf(" 6. Entry Report   (from file)\n");
    printf(" 7. Exit Report    (from file)\n");
    printf(" 8. Payment Report (from file)\n");
    printf(" 9. Revenue Summary\n");
    printf("10. Change Rates / Settings\n");
    printf("11. Union Demo (shared memory)\n");
    printf(" 0. Exit\n");
    printf("============================================\n");
}

int main(void)
{
    ParkingSlot   slots[MAX_SLOTS];
    ParkingRecord records[MAX_RECORDS];
    int recordCount = 0;
    int choice;

    initSlots(slots);
    initLogFiles();            /* fresh log files for this session */

    do {
        printMenu();
        choice = readInt("Enter choice: ", 0, 11);
        switch (choice) {
            case 1:  vehicleEntry(slots, records, &recordCount);      break;
            case 2:  vehicleExit(slots, records, &recordCount);       break;
            case 3:  showSlots(slots);                                break;
            case 4:  searchVehicle(records, recordCount);             break;
            case 5:  showActiveVehicles(records, recordCount);        break;
            case 6:  showEntryReport();                               break;
            case 7:  showExitReport();                                break;
            case 8:  showPaymentReport();                             break;
            case 9:  revenueSummary();                                break;
            case 10: updateSettings();                                break;
            case 11: showUnionDemo();                                 break;
            case 0:  printf("Goodbye!\n");                            break;
        }
    } while (choice != 0);

    return 0;
}


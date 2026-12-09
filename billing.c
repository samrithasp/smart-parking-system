/* billing.c - MODULE 3: Vehicle exit, fee calculation and payment
   Concepts: auto storage class, extern settings, pointers, file pointers */
#include "parking.h"

/* Fee rules (uses extern settings from main.c):
   - stay <= graceMinutes            -> FREE
   - otherwise                       -> rate x hours (partial hour rounded up)
   - fee never exceeds dailyCap x number of days                      */
double calculateParkingFee(ParkingRecord *r)
{
    auto double seconds = difftime(r->exitTime, r->entryTime);   /* auto locals */
    auto int minutes = (int)((seconds + 59.0) / 60.0);           /* round up   */
    auto int billableHours;
    auto int days;
    auto double fee;
    auto double cap;

    r->hours = seconds / 3600.0;
    if (minutes <= graceMinutes)
        return 0.0;

    billableHours = (minutes + 59) / 60;
    days = (minutes + 1439) / 1440;
    fee  = billableHours * ratePerHour[r->vehicle.type];
    cap  = days * dailyCap[r->vehicle.type];
    if (fee > cap) fee = cap;
    return fee;
}

void vehicleExit(ParkingSlot *slots, ParkingRecord *records, int *recordCount)
{
    char idStr[32];
    ParkingRecord *r;
    int mins;

    readString("Enter Registration No or PASS<id> (e.g. PASS123): ", idStr, sizeof idStr);
    toUpperStr(idStr);
    r = findActiveRecord(records, *recordCount, idStr);
    if (!r) {
        printf("No parked vehicle found with ID %s.\n", idStr);
        return;
    }

    mins = readInt("Minutes parked (0 = use real clock, 1-43200 = simulate for demo): ", 0, 43200);
    r->exitTime = (mins > 0) ? r->entryTime + (time_t)mins * 60 : time(NULL);

    r->fee = calculateParkingFee(r);
    r->active = 0;
    releaseSlot(slots, r->slotNo);
    saveExitAndPayment(r);
    printReceipt(r);
}

/* Writes exit and payment records to their files. */
void saveExitAndPayment(const ParkingRecord *r)
{
    FILE *fx, *fp;
    char idStr[32];
    idToString(&r->vehicle, idStr, sizeof idStr);

    fx = fopen(EXIT_FILE, "a");
    if (fx) {
        fprintf(fx, "%d %s %ld %.2f %.2f\n", r->recordId, idStr,
                (long)r->exitTime, r->hours, r->fee);
        fclose(fx);
    } else printf("Warning: could not write %s\n", EXIT_FILE);

    fp = fopen(PAYMENT_FILE, "a");
    if (fp) {
        fprintf(fp, "%d %s %.2f PAID\n", r->recordId, idStr, r->fee);
        fclose(fp);
    } else printf("Warning: could not write %s\n", PAYMENT_FILE);
}

void printReceipt(const ParkingRecord *r)
{
    char idStr[32], in[32], out[32];
    struct tm *t;
    idToString(&r->vehicle, idStr, sizeof idStr);

    t = localtime(&r->entryTime); strftime(in, sizeof in, "%d-%m-%Y %H:%M", t);
    t = localtime(&r->exitTime);  strftime(out, sizeof out, "%d-%m-%Y %H:%M", t);

    printf("\n------------- PARKING RECEIPT -------------\n");
    printf(" Record ID : %d\n", r->recordId);
    printf(" Vehicle   : %s (%s)\n", idStr, typeName(r->vehicle.type));
    printf(" Owner     : %s\n", r->vehicle.owner);
    printf(" Slot      : %d\n", r->slotNo);
    printf(" Entry     : %s\n", in);
    printf(" Exit      : %s\n", out);
    printf(" Duration  : %.2f hours\n", r->hours);
    if (r->fee == 0.0)
        printf(" Fee       : Rs. 0.00 (within %d-minute free period)\n", graceMinutes);
    else
        printf(" Fee       : Rs. %.2f\n", r->fee);
    printf("-------------------------------------------\n");
}

/* Admin: changes the shared extern settings. */
void updateSettings(void)
{
    int t;
    printf("\nCurrent settings: free period %d min\n", graceMinutes);
    for (t = BIKE; t <= TRUCK; t++)
        printf("  %-6s Rs. %.2f/hour, daily cap Rs. %.2f\n", typeName(t),
               ratePerHour[t], dailyCap[t]);

    graceMinutes = readInt("New free period in minutes (0-120): ", 0, 120);
    for (t = BIKE; t <= TRUCK; t++) {
        char p[64];
        snprintf(p, sizeof p, "New hourly rate for %s (1-500): ", typeName(t));
        ratePerHour[t] = readInt(p, 1, 500);
        snprintf(p, sizeof p, "New daily cap for %s (1-5000): ", typeName(t));
        dailyCap[t] = readInt(p, 1, 5000);
    }
    printf("Settings updated.\n");
}

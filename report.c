/* report.c - MODULE 4: Entry/exit/payment reports and revenue summary
   Concepts: file pointers (fopen, fscanf, fclose), arrays via pointers */
#include "parking.h"

/* Starts each session with empty log files. */
void initLogFiles(void)
{
    const char *files[3] = { ENTRY_FILE, EXIT_FILE, PAYMENT_FILE };
    int i;
    for (i = 0; i < 3; i++) {
        FILE *fp = fopen(files[i], "w");
        if (fp) fclose(fp);
    }
}

void showActiveVehicles(const ParkingRecord *records, int count)
{
    int i, n = 0;
    char idStr[32], in[32];
    struct tm *t;

    printf("\n%-8s %-14s %-7s %-6s %s\n", "Record", "Vehicle", "Type", "Slot", "Entry time");
    printf("---------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        if (!records[i].active) continue;
        idToString(&records[i].vehicle, idStr, sizeof idStr);
        t = localtime(&records[i].entryTime);
        strftime(in, sizeof in, "%d-%m %H:%M", t);
        printf("%-8d %-14s %-7s %-6d %s\n", records[i].recordId, idStr,
               typeName(records[i].vehicle.type), records[i].slotNo, in);
        n++;
    }
    if (n == 0) printf("(no vehicles parked right now)\n");
    else printf("Total parked: %d\n", n);
}

void showEntryReport(void)
{
    FILE *fp = fopen(ENTRY_FILE, "r");
    int id, idType, type, slot, n = 0;
    long tm;
    char idStr[32], buf[32];

    if (!fp) { printf("No entry log found.\n"); return; }
    printf("\n=== VEHICLE ENTRY REPORT ===\n");
    printf("%-8s %-14s %-7s %-6s %s\n", "Record", "Vehicle", "Type", "Slot", "Entry time");
    while (fscanf(fp, "%d %31s %d %d %d %ld", &id, idStr, &idType, &type, &slot, &tm) == 6) {
        time_t t = (time_t)tm;
        strftime(buf, sizeof buf, "%d-%m-%Y %H:%M", localtime(&t));
        printf("%-8d %-14s %-7s %-6d %s\n", id, idStr, typeName(type), slot, buf);
        n++;
    }
    fclose(fp);
    printf("Total entries: %d\n", n);
}

void showExitReport(void)
{
    FILE *fp = fopen(EXIT_FILE, "r");
    int id, n = 0;
    long tm;
    double hours, fee;
    char idStr[32], buf[32];

    if (!fp) { printf("No exit log found.\n"); return; }
    printf("\n=== VEHICLE EXIT REPORT ===\n");
    printf("%-8s %-14s %-18s %-9s %s\n", "Record", "Vehicle", "Exit time", "Hours", "Fee (Rs.)");
    while (fscanf(fp, "%d %31s %ld %lf %lf", &id, idStr, &tm, &hours, &fee) == 5) {
        time_t t = (time_t)tm;
        strftime(buf, sizeof buf, "%d-%m-%Y %H:%M", localtime(&t));
        printf("%-8d %-14s %-18s %-9.2f %.2f\n", id, idStr, buf, hours, fee);
        n++;
    }
    fclose(fp);
    printf("Total exits: %d\n", n);
}

void showPaymentReport(void)
{
    FILE *fp = fopen(PAYMENT_FILE, "r");
    int id, n = 0;
    double fee;
    char idStr[32], status[16];

    if (!fp) { printf("No payment log found.\n"); return; }
    printf("\n=== PAYMENT REPORT ===\n");
    printf("%-8s %-14s %-12s %s\n", "Record", "Vehicle", "Amount(Rs.)", "Status");
    while (fscanf(fp, "%d %31s %lf %15s", &id, idStr, &fee, status) == 4) {
        printf("%-8d %-14s %-12.2f %s\n", id, idStr, fee, status);
        n++;
    }
    fclose(fp);
    printf("Total payments: %d\n", n);
}

void revenueSummary(void)
{
    FILE *fp = fopen(PAYMENT_FILE, "r");
    int id, n = 0, free_n = 0;
    double fee, total = 0.0, highest = 0.0;
    char idStr[32], status[16];

    if (!fp) { printf("No payment log found.\n"); return; }
    while (fscanf(fp, "%d %31s %lf %15s", &id, idStr, &fee, status) == 4) {
        n++;
        total += fee;
        if (fee == 0.0) free_n++;
        if (fee > highest) highest = fee;
    }
    fclose(fp);

    printf("\n=== REVENUE SUMMARY ===\n");
    printf("Vehicles billed   : %d (free within grace period: %d)\n", n, free_n);
    printf("Total revenue     : Rs. %.2f\n", total);
    printf("Average per exit  : Rs. %.2f\n", n ? total / n : 0.0);
    printf("Highest single fee: Rs. %.2f\n", highest);
}

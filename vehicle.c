/* vehicle.c - MODULE 1: Vehicle registration and entry
   Concepts: structures, union (+ type indicator), pointers, static, file pointers */
#include "parking.h"

/* Converts the active union member into a printable string. */
void idToString(const Vehicle *v, char *out, size_t n)
{
    if (v->idType == ID_REG)
        snprintf(out, n, "%s", v->id.regNo);
    else
        snprintf(out, n, "PASS%d", v->id.passId);
}

/* Fills a Vehicle through a pointer. The user picks which union member is used. */
int registerVehicle(Vehicle *v)
{
    memset(v, 0, sizeof *v);
    v->idType = readInt("Identify by 1) Registration No  2) Parking Pass ID : ", 1, 2);
    if (v->idType == ID_REG) {
        readString("Registration number (no spaces): ", v->id.regNo, PLATE_LEN);
        toUpperStr(v->id.regNo);
    } else {
        v->id.passId = readInt("Pass ID (1-99999): ", 1, 99999);
    }
    v->type = readInt("Vehicle type 1) Bike  2) Car  3) Truck : ", 1, 3);
    readString("Owner name: ", v->owner, sizeof v->owner);
    return 1;
}

/* Returns pointer to the active record of a vehicle, or NULL. */
ParkingRecord *findActiveRecord(ParkingRecord *records, int count, const char *idStr)
{
    int i;
    char cur[32];
    for (i = 0; i < count; i++) {
        if (!records[i].active) continue;
        idToString(&records[i].vehicle, cur, sizeof cur);
        if (strcmp(cur, idStr) == 0)
            return &records[i];
    }
    return NULL;
}

/* Registers a vehicle, allocates a slot and writes the entry record to file. */
void vehicleEntry(ParkingSlot *slots, ParkingRecord *records, int *recordCount)
{
    static int totalEntries = 0;   /* static: keeps its value between calls */
    Vehicle v;
    char idStr[32];
    int idx;
    ParkingRecord *r;
    FILE *fp;

    if (*recordCount >= MAX_RECORDS) {
        printf("Record storage full.\n");
        return;
    }
    registerVehicle(&v);
    idToString(&v, idStr, sizeof idStr);

    if (findActiveRecord(records, *recordCount, idStr)) {
        printf("Vehicle %s is already parked.\n", idStr);
        return;
    }

    idx = allocateSlot(slots, &v);
    if (idx < 0) {
        printf("Sorry, no vacant slot available for a %s.\n", typeName(v.type));
        return;
    }

    r = &records[*recordCount];
    r->recordId  = 1000 + *recordCount + 1;
    r->vehicle   = v;
    r->slotNo    = slots[idx].slotNo;
    r->entryTime = time(NULL);
    r->exitTime  = 0;
    r->hours     = 0.0;
    r->fee       = 0.0;
    r->active    = 1;
    (*recordCount)++;
    totalEntries++;

    fp = fopen(ENTRY_FILE, "a");
    if (fp) {
        fprintf(fp, "%d %s %d %d %d %ld\n", r->recordId, idStr, v.idType,
                v.type, r->slotNo, (long)r->entryTime);
        fclose(fp);
    } else {
        printf("Warning: could not write %s\n", ENTRY_FILE);
    }

    printf("\nEntry recorded. Record ID %d | Vehicle %s (%s) | Slot %d\n",
           r->recordId, idStr, typeName(v.type), r->slotNo);
    printf("Total vehicles handled this session: %d\n", totalEntries);
    if (slots[idx].type != v.type)
        printf("Note: %s slots were full, so a larger %s slot was given (you pay your own vehicle rate).\n",
               typeName(v.type), typeName(slots[idx].type));
}

void searchVehicle(ParkingRecord *records, int count)
{
    char idStr[32];
    ParkingRecord *r;
    readString("Enter Registration No or PASS<id> (e.g. PASS123): ", idStr, sizeof idStr);
    toUpperStr(idStr);
    r = findActiveRecord(records, count, idStr);
    if (!r) {
        printf("%s is not currently parked.\n", idStr);
        return;
    }
    printf("Found: %s | %s | Owner %s | Slot %d | Record %d\n", idStr,
           typeName(r->vehicle.type), r->vehicle.owner, r->slotNo, r->recordId);
}

/* Demonstrates shared memory: writing one member changes the other. */
void showUnionDemo(void)
{
    VehicleId u;
    Vehicle demo;
    char text[32];

    printf("\n--- UNION DEMO ---\n");
    printf("sizeof(VehicleId) = %zu bytes (= size of its largest member, regNo[%d])\n",
           sizeof(VehicleId), PLATE_LEN);

    memset(&demo, 0, sizeof demo);
    demo.idType = ID_PASS;
    demo.id.passId = 4521;
    idToString(&demo, text, sizeof text);
    printf("1) Stored passId = 4521 (idType = ID_PASS) -> shown as %s\n", text);

    memset(&u, 0, sizeof u);
    u.passId = 4521;
    printf("2) Same memory, passId = %d\n", u.passId);
    strcpy(u.regNo, "KA01AB1234");
    printf("3) Now regNo = \"KA01AB1234\" written into the SAME memory\n");
    printf("   regNo  = %s\n", u.regNo);
    printf("   passId = %d  <-- value changed/garbage, because members share memory\n", u.passId);
    printf("That is why the idType indicator tells us which member is active.\n");
}

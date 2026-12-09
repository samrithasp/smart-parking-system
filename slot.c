/* slot.c - MODULE 2: Parking slot management
   Concepts: arrays, pointers, register storage class, structures */
#include "parking.h"

/* Slots 1-5 Bike, 6-15 Car, 16-20 Truck */
void initSlots(ParkingSlot *slots)
{
    int i;
    for (i = 0; i < totalSlots; i++) {
        slots[i].slotNo   = i + 1;
        slots[i].type     = (i < 5) ? BIKE : (i < 15) ? CAR : TRUCK;
        slots[i].occupied = 0;
        slots[i].occupant[0] = '\0';
    }
}

/* Finds and reserves a vacant slot. Returns array index or -1.
   Tries the exact slot type first, then larger slot types (overflow upgrade). */
int allocateSlot(ParkingSlot *slots, const Vehicle *v)
{
    register int i;          /* register: hint for a frequently used loop counter */
    register int t;
    char idStr[32];

    for (t = v->type; t <= TRUCK; t++) {
        for (i = 0; i < totalSlots; i++) {
            if (!slots[i].occupied && slots[i].type == t) {
                slots[i].occupied = 1;
                idToString(v, idStr, sizeof idStr);
                snprintf(slots[i].occupant, PLATE_LEN, "%.15s", idStr);
                return i;
            }
        }
    }
    return -1;
}

void releaseSlot(ParkingSlot *slots, int slotNo)
{
    ParkingSlot *s = &slots[slotNo - 1];
    s->occupied = 0;
    s->occupant[0] = '\0';
}

/* type 0 = count all vacant slots */
int countVacant(const ParkingSlot *slots, int type)
{
    int i, n = 0;
    for (i = 0; i < totalSlots; i++)
        if (!slots[i].occupied && (type == 0 || slots[i].type == type))
            n++;
    return n;
}

void showSlots(const ParkingSlot *slots)
{
    int i;
    printf("\n%-6s %-7s %-9s %s\n", "Slot", "Type", "Status", "Vehicle");
    printf("------------------------------------------\n");
    for (i = 0; i < totalSlots; i++) {
        printf("%-6d %-7s %-9s %s\n", slots[i].slotNo, typeName(slots[i].type),
               slots[i].occupied ? "OCCUPIED" : "VACANT",
               slots[i].occupied ? slots[i].occupant : "-");
    }
    printf("------------------------------------------\n");
    printf("Vacant: %d / %d  (Bike %d, Car %d, Truck %d)\n",
           countVacant(slots, 0), totalSlots, countVacant(slots, BIKE),
           countVacant(slots, CAR), countVacant(slots, TRUCK));
}

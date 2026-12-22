#include "parking.h"

// Definition of extern global variables declared in parking.h
const double hourlyRateBike = 20.0;
const double hourlyRateCar  = 50.0;
const double hourlyRateEV   = 40.0;
int totalSlots = MAX_SLOTS;

ParkingSlot slots[MAX_SLOTS];
ParkingRecord records[MAX_RECORDS];
int recordCount = 0;

// Initialize parking slots: 1-6 Bike, 7-16 Car, 17-20 EV
void initSlots(void) {
    register int i; // register storage class for fast loop counter
    for (i = 0; i < totalSlots; i++) {
        slots[i].slotNumber = i + 1;
        slots[i].isOccupied = 0;
        slots[i].entryTime = 0;
        if (i < 6) {
            slots[i].slotType = 1; // Bike
        } else if (i < 16) {
            slots[i].slotType = 2; // Car
        } else {
            slots[i].slotType = 3; // EV
        }
    }
}

// Allocate the first vacant slot matching vehicle type using pointers
int allocateSlot(ParkingSlot *slotArray, int vehicleType) {
    register int i; // register loop counter for slot searches
    for (i = 0; i < totalSlots; i++) {
        if ((slotArray + i)->isOccupied == 0 && (slotArray + i)->slotType == vehicleType) {
            return i; // Return index of free slot
        }
    }
    return -1; // No slot available
}

// Handle vehicle entry & increment static total parking counter
void vehicleEntry(ParkingSlot *slotArray, ParkingRecord *recArray, int *count) {
    // static storage class retains value between function calls
    static int totalParkingCount = 0;
    auto int vType, idChoice, slotIdx; // auto local variables

    printf("\n--- VEHICLE ENTRY ---\n");
    printf("Select Vehicle Type (1: Bike, 2: Car, 3: EV): ");
    if (scanf("%d", &vType) != 1 || vType < 1 || vType > 3) {
        printf("Invalid vehicle type.\n");
        while (getchar() != '\n');
        return;
    }

    slotIdx = allocateSlot(slotArray, vType);
    if (slotIdx == -1) {
        printf("Sorry! No vacant slots available for this vehicle type.\n");
        return;
    }

    Vehicle *v = &(slotArray[slotIdx].parkedVehicle);
    v->vehicleType = vType;

    printf("Owner Name: ");
    scanf(" %[^\n]", v->ownerName);

    printf("ID Type (1: Registration Number, 2: Monthly Pass ID): ");
    scanf("%d", &idChoice);
    v->idType = (idChoice == 2) ? 2 : 1;

    if (v->idType == 1) {
        printf("Enter Registration Number (e.g., TN39AB1234): ");
        scanf("%19s", v->id.regNumber);
    } else {
        printf("Enter Parking Pass ID (e.g., PASS101): ");
        scanf("%19s", v->id.passID);
    }

    slotArray[slotIdx].isOccupied = 1;
    slotArray[slotIdx].entryTime = time(NULL);

    // Log into ParkingRecord array
    if (*count < MAX_RECORDS) {
        ParkingRecord *r = &recArray[*count];
        r->recordID = *count + 1;
        r->slotNumber = slotArray[slotIdx].slotNumber;
        r->idType = v->idType;
        strcpy(r->identifier, (v->idType == 1) ? v->id.regNumber : v->id.passID);
        r->vehicleType = v->vehicleType;
        strcpy(r->ownerName, v->ownerName);
        r->entryTime = slotArray[slotIdx].entryTime;
        r->exitTime = 0;
        r->durationHours = 0.0;
        r->fee = 0.0;
        r->isActive = 1;
        (*count)++;
    }

    totalParkingCount++;
    printf("\n[SUCCESS] Slot %d allocated to %s (%s).\n",
           slotArray[slotIdx].slotNumber,
           v->ownerName,
           (v->idType == 1) ? v->id.regNumber : v->id.passID);
    printf("[SESSION STAT] Total entries processed this session (static count): %d\n", totalParkingCount);
    saveParkingData(recArray, *count);
}

// Visual display of parking slot availability
void displaySlots(const ParkingSlot *slotArray) {
    register int i;
    int vacant = 0;
    printf("\n--- LIVE PARKING SLOT STATUS ---\n");
    printf("Legend: [FREE] = Vacant | [OCC] = Occupied\n\n");
    for (i = 0; i < totalSlots; i++) {
        const char *typeStr = (slotArray[i].slotType == 1) ? "Bike" :
                              (slotArray[i].slotType == 2) ? "Car " : "EV  ";
        if (!slotArray[i].isOccupied) {
            printf("Slot %2d (%s): [FREE]  ", slotArray[i].slotNumber, typeStr);
            vacant++;
        } else {
            printf("Slot %2d (%s): [OCC ]  ", slotArray[i].slotNumber, typeStr);
        }
        if ((i + 1) % 2 == 0) printf("\n");
    }
    printf("\nTotal Vacant Slots: %d / %d\n", vacant, totalSlots);
}

// Helper to demonstrate union shared memory behavior for viva
void demonstrateUnionMemory(void) {
    VehicleID demo;
    printf("\n--- UNION SHARED MEMORY DEMO ---\n");
    printf("Size of VehicleID union: %lu bytes\n", (unsigned long)sizeof(VehicleID));
    strcpy(demo.regNumber, "TN39XY9999");
    printf("After setting regNumber: %s\n", demo.regNumber);
    strcpy(demo.passID, "PASS-500");
    printf("After setting passID   : %s\n", demo.passID);
    printf("Reading regNumber now (overwritten due to shared memory): %s\n", demo.regNumber);
}

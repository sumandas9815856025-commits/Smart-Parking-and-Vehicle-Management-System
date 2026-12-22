#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SLOTS 20
#define MAX_RECORDS 100
#define DATA_FILE "parking_records.txt"

// Union to store alternative vehicle identification details (shared memory)
typedef union {
    char regNumber[20];   // Tag 1: Standard Vehicle Registration Number
    char passID[20];      // Tag 2: Monthly Parking Pass ID
} VehicleID;

// Structure 1: Vehicle
typedef struct {
    int idType;           // 1 = Registration Number, 2 = Parking Pass ID
    VehicleID id;         // Union member
    int vehicleType;      // 1 = Bike, 2 = Car, 3 = EV
    char ownerName[40];
} Vehicle;

// Structure 2: ParkingSlot
typedef struct {
    int slotNumber;
    int slotType;         // 1 = Bike, 2 = Car, 3 = EV
    int isOccupied;       // 0 = Vacant, 1 = Occupied
    Vehicle parkedVehicle;
    time_t entryTime;
} ParkingSlot;

// Structure 3: ParkingRecord (for entry/exit history & billing)
typedef struct {
    int recordID;
    int slotNumber;
    int idType;
    char identifier[20];
    int vehicleType;
    char ownerName[40];
    time_t entryTime;
    time_t exitTime;
    double durationHours;
    double fee;
    int isActive;         // 1 = Currently Parked, 0 = Exited
} ParkingRecord;

// Global configuration variables (extern declaration & definition in single-file mode)
extern const double hourlyRateBike;
extern const double hourlyRateCar;
extern const double hourlyRateEV;
extern int totalSlots;

const double hourlyRateBike = 20.0;
const double hourlyRateCar  = 50.0;
const double hourlyRateEV   = 40.0;
int totalSlots = MAX_SLOTS;

// Shared state arrays
ParkingSlot slots[MAX_SLOTS];
ParkingRecord records[MAX_RECORDS];
int recordCount = 0;

// Function Prototypes
void initSlots(void);
int allocateSlot(ParkingSlot *slotArray, int vehicleType);
void vehicleEntry(ParkingSlot *slotArray, ParkingRecord *recArray, int *count);
void displaySlots(const ParkingSlot *slotArray);
void demonstrateUnionMemory(void);
double calculateParkingFee(int vehicleType, int idType, double durationHours);
void vehicleExit(ParkingSlot *slotArray, ParkingRecord *recArray, int count);
void generateReport(const ParkingRecord *recArray, int count);
void saveParkingData(const ParkingRecord *recArray, int count);
void loadParkingData(ParkingSlot *slotArray, ParkingRecord *recArray, int *count);

// ==========================================
// MAIN FUNCTION
// ==========================================
int main(void) {
    initSlots();
    loadParkingData(slots, records, &recordCount);

    int choice;
    do {
        printf("\n============================================\n");
        printf("   SMART PARKING & VEHICLE MANAGEMENT\n");
        printf("============================================\n");
        printf("1. Vehicle Entry (Allocate Slot)\n");
        printf("2. Vehicle Exit (Calculate Fee & Receipt)\n");
        printf("3. Display Live Parking Slots\n");
        printf("4. Generate Entry/Exit & Revenue Report\n");
        printf("5. Union Shared-Memory Demo (Viva)\n");
        printf("6. Save & Exit\n");
        printf("--------------------------------------------\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                vehicleEntry(slots, records, &recordCount);
                break;
            case 2:
                vehicleExit(slots, records, recordCount);
                break;
            case 3:
                displaySlots(slots);
                break;
            case 4:
                generateReport(records, recordCount);
                break;
            case 5:
                demonstrateUnionMemory();
                break;
            case 6:
                saveParkingData(records, recordCount);
                printf("Records saved to %s. Exiting...\n", DATA_FILE);
                break;
            default:
                printf("Invalid choice! Please select 1-6.\n");
        }
    } while (choice != 6);

    return 0;
}

// ==========================================
// MEMBER 1: CORE & ENTRY MODULE
// ==========================================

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

// ==========================================
// MEMBER 2: EXIT, BILLING & REPORTING MODULE
// ==========================================

// Calculate parking fee using auto local variables and global rates
double calculateParkingFee(int vehicleType, int idType, double durationHours) {
    auto double baseRate = 0.0;
    auto double billableHours = durationHours;

    // Pass holders receive free parking (already prepaid)
    if (idType == 2) {
        return 0.0;
    }

    // Minimum charge of 1 hour
    if (billableHours < 1.0) {
        billableHours = 1.0;
    }

    if (vehicleType == 1) {
        baseRate = hourlyRateBike;
    } else if (vehicleType == 2) {
        baseRate = hourlyRateCar;
    } else {
        baseRate = hourlyRateEV;
    }

    auto double totalFee = billableHours * baseRate;
    return totalFee;
}

// Process vehicle exit, calculate duration/fee, and free slot
void vehicleExit(ParkingSlot *slotArray, ParkingRecord *recArray, int count) {
    int slotNum;
    register int i;
    int foundRec = -1;

    printf("\n--- VEHICLE EXIT ---\n");
    printf("Enter Slot Number to exit (1-%d): ", totalSlots);
    if (scanf("%d", &slotNum) != 1 || slotNum < 1 || slotNum > totalSlots) {
        printf("Invalid slot number.\n");
        while (getchar() != '\n');
        return;
    }

    if (!slotArray[slotNum - 1].isOccupied) {
        printf("Slot %d is already vacant.\n", slotNum);
        return;
    }

    // Find active record for this slot
    for (i = count - 1; i >= 0; i--) {
        if (recArray[i].slotNumber == slotNum && recArray[i].isActive == 1) {
            foundRec = i;
            break;
        }
    }

    time_t exitTime = time(NULL);
    double seconds = difftime(exitTime, slotArray[slotNum - 1].entryTime);
    double hours = seconds / 3600.0;

    // Option to simulate hours for live demo presentations
    double demoHours = 0.0;
    printf("Actual elapsed time: %.4f hrs. Enter simulated hours (or 0 to use actual): ", hours);
    if (scanf("%lf", &demoHours) == 1 && demoHours > 0) {
        hours = demoHours;
    }

    Vehicle *v = &slotArray[slotNum - 1].parkedVehicle;
    double fee = calculateParkingFee(v->vehicleType, v->idType, hours);

    // Update record
    if (foundRec != -1) {
        recArray[foundRec].exitTime = exitTime;
        recArray[foundRec].durationHours = hours;
        recArray[foundRec].fee = fee;
        recArray[foundRec].isActive = 0;
    }

    // Free slot
    slotArray[slotNum - 1].isOccupied = 0;
    slotArray[slotNum - 1].entryTime = 0;

    printf("\n--- PARKING RECEIPT ---\n");
    printf("Slot Freed : %d\n", slotNum);
    printf("Owner      : %s\n", v->ownerName);
    printf("ID (%s): %s\n",
           (v->idType == 1) ? "RegNo" : "PassID",
           (v->idType ==

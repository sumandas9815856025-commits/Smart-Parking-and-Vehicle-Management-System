#include "parking.h"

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

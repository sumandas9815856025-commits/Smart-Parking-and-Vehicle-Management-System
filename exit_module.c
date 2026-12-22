#include "parking.h"

// Calculate parking fee using auto local variables and extern global rates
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
           (v->idType == 1) ? v->id.regNumber : v->id.passID);
    printf("Duration   : %.2f hours\n", hours);
    printf("Total Fee  : Rs. %.2f %s\n", fee, (v->idType == 2) ? "(Prepaid Pass Holder)" : "");
    printf("-----------------------\n");

    saveParkingData(recArray, count);
}

// Generate entry/exit & revenue report
void generateReport(const ParkingRecord *recArray, int count) {
    register int i;
    double totalRevenue = 0.0;
    int activeCount = 0;

    printf("\n==================== PARKING REPORT ====================\n");
    printf("%-4s %-5s %-12s %-15s %-8s %-8s %-8s\n",
           "ID", "Slot", "Identifier", "Owner", "Status", "Hours", "Fee(Rs)");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-4d %-5d %-12s %-15.15s %-8s %-8.2f %-8.2f\n",
               recArray[i].recordID,
               recArray[i].slotNumber,
               recArray[i].identifier,
               recArray[i].ownerName,
               recArray[i].isActive ? "PARKED" : "EXITED",
               recArray[i].durationHours,
               recArray[i].fee);
        totalRevenue += recArray[i].fee;
        if (recArray[i].isActive) activeCount++;
    }

    printf("--------------------------------------------------------\n");
    printf("Total Records: %d | Currently Parked: %d | Total Revenue: Rs. %.2f\n",
           count, activeCount, totalRevenue);
    printf("========================================================\n");
}

// File Handling: Save records to text file using FILE *
void saveParkingData(const ParkingRecord *recArray, int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) {
        printf("Error: Could not open %s for writing.\n", DATA_FILE);
        return;
    }

    register int i;
    fprintf(fp, "%d\n", count);
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%d|%d|%s|%d|%s|%ld|%ld|%.2f|%.2f|%d\n",
                recArray[i].recordID,
                recArray[i].slotNumber,
                recArray[i].idType,
                recArray[i].identifier,
                recArray[i].vehicleType,
                recArray[i].ownerName,
                (long)recArray[i].entryTime,
                (long)recArray[i].exitTime,
                recArray[i].durationHours,
                recArray[i].fee,
                recArray[i].isActive);
    }
    fclose(fp);
}

// File Handling: Load records from text file on startup
void loadParkingData(ParkingSlot *slotArray, ParkingRecord *recArray, int *count) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) {
        return; // No existing file yet
    }

    if (fscanf(fp, "%d\n", count) != 1) {
        fclose(fp);
        *count = 0;
        return;
    }

    register int i;
    for (i = 0; i < *count && i < MAX_RECORDS; i++) {
        long entryT, exitT;
        fscanf(fp, "%d|%d|%d|%19[^|]|%d|%39[^|]|%ld|%ld|%lf|%lf|%d\n",
               &recArray[i].recordID,
               &recArray[i].slotNumber,
               &recArray[i].idType,
               recArray[i].identifier,
               &recArray[i].vehicleType,
               recArray[i].ownerName,
               &entryT,
               &exitT,
               &recArray[i].durationHours,
               &recArray[i].fee,
               &recArray[i].isActive);
        recArray[i].entryTime = (time_t)entryT;
        recArray[i].exitTime = (time_t)exitT;

        // Restore occupied slot state
        if (recArray[i].isActive && recArray[i].slotNumber >= 1 && recArray[i].slotNumber <= totalSlots) {
            int idx = recArray[i].slotNumber - 1;
            slotArray[idx].isOccupied = 1;
            slotArray[idx].entryTime = recArray[i].entryTime;
            slotArray[idx].parkedVehicle.idType = recArray[i].idType;
            slotArray[idx].parkedVehicle.vehicleType = recArray[i].vehicleType;
            strcpy(slotArray[idx].parkedVehicle.ownerName, recArray[i].ownerName);
            if (recArray[i].idType == 1)
                strcpy(slotArray[idx].parkedVehicle.id.regNumber, recArray[i].identifier);
            else
                strcpy(slotArray[idx].parkedVehicle.id.passID, recArray[i].identifier);
        }
    }
    fclose(fp);
}

#include <stdio.h>
#include <string.h>
#define MAX_PARKING_SLOTS 100

// Define the structure for vehicle information
struct Vehicle {
    int slot;
    char vehicleNumber[20];
    char ownerName[50];
    char vehicleType[10];  // Car, Bike, etc.
};

// Function to display the main menu
void displayMenu() {
    printf("\n--- Parking Management System ---\n");
    printf("1. Park Vehicle\n");
    printf("2. Remove Vehicle\n");
    printf("3. Display Parked Vehicles\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

// Function to park a vehicle
int parkVehicle(struct Vehicle vehicles[], int count) {
    if (count >= MAX_PARKING_SLOTS) {
        printf("Parking is full!\n");
        return count;
    }

    printf("Enter vehicle number: ");
    scanf("%s", vehicles[count].vehicleNumber);

    printf("Enter owner name: ");
    scanf("%s", vehicles[count].ownerName);

    printf("Enter vehicle type (Car/Bike): ");
    scanf("%s", vehicles[count].vehicleType);

    vehicles[count].slot = count + 1;

    printf("Vehicle parked at slot %d\n", vehicles[count].slot);

    return count + 1; // Increase the count of parked vehicles
}

// Function to remove a vehicle based on slot number
int removeVehicle(struct Vehicle vehicles[], int count, int slot) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (vehicles[i].slot == slot) {
            found = 1;
            for (int j = i; j < count - 1; j++) {
                vehicles[j] = vehicles[j + 1];
                vehicles[j].slot = j + 1;
            }
            count--;
            printf("Vehicle removed from slot %d\n", slot);
            break;
        }
    }
    if (!found) {
        printf("Vehicle not found at slot %d\n", slot);
    }
    return count;
}

// Function to display all parked vehicles
void displayVehicles(struct Vehicle vehicles[], int count) {
    if (count == 0) {
        printf("No vehicles are currently parked.\n");
        return;
    }

    printf("\nSlot\tVehicle No\tOwner\t\tType\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t\t%s\t\t%s\n",
               vehicles[i].slot,
               vehicles[i].vehicleNumber,
               vehicles[i].ownerName,
               vehicles[i].vehicleType);
    }
}

// Main function
int main() {
    struct Vehicle vehicles[MAX_PARKING_SLOTS];
    int count = 0;
    int choice, slot;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                count = parkVehicle(vehicles, count);
                break;
            case 2:
                printf("Enter slot number to remove: ");
                scanf("%d", &slot);
                count = removeVehicle(vehicles, count, slot);
                break;
            case 3:
                displayVehicles(vehicles, count);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

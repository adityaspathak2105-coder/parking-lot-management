/*
 * Parking Lot Management System
 * Simulates car parking using a Stack (LIFO)
 */

#include <stdio.h>
#include <string.h>

#define MAX_CAPACITY 10
#define PLATE_LEN    10

/* ── Stack definition ─────────────────────────────────── */
typedef struct {
    char plates[MAX_CAPACITY][PLATE_LEN];
    int  top;
} ParkingLot;

/* ── Stack operations ─────────────────────────────────── */
void init(ParkingLot *lot) {
    lot->top = -1;
}

int isFull(ParkingLot *lot) {
    return lot->top == MAX_CAPACITY - 1;
}

int isEmpty(ParkingLot *lot) {
    return lot->top == -1;
}

/* Park a car (push) */
int parkCar(ParkingLot *lot, const char *plate) {
    if (isFull(lot)) {
        printf("  [!] Lot is FULL. Cannot park %s.\n", plate);
        return 0;
    }
    lot->top++;
    strncpy(lot->plates[lot->top], plate, PLATE_LEN - 1);
    lot->plates[lot->top][PLATE_LEN - 1] = '\0';
    printf("  [+] Car %-10s parked at slot %d.\n", plate, lot->top + 1);
    return 1;
}

/* Remove a car (pop) */
int removeCar(ParkingLot *lot) {
    if (isEmpty(lot)) {
        printf("  [!] Lot is EMPTY. No car to remove.\n");
        return 0;
    }
    printf("  [-] Car %-10s removed from slot %d.\n",
           lot->plates[lot->top], lot->top + 1);
    lot->top--;
    return 1;
}

/* Peek at the last parked car (top of stack) */
void peekCar(ParkingLot *lot) {
    if (isEmpty(lot)) {
        printf("  [!] Lot is empty.\n");
        return;
    }
    printf("  [*] Last parked car: %s (slot %d)\n",
           lot->plates[lot->top], lot->top + 1);
}

/* Display all parked cars (top → bottom) */
void displayLot(ParkingLot *lot) {
    if (isEmpty(lot)) {
        printf("  Lot is empty.\n");
        return;
    }
    printf("  Slot | Plate\n");
    printf("  -----|----------\n");
    for (int i = lot->top; i >= 0; i--) {
        printf("   %3d | %s\n", i + 1, lot->plates[i]);
    }
}

/* ── Menu ─────────────────────────────────────────────── */
void printMenu(void) {
    printf("\n===== Parking Lot Management =====\n");
    printf("  1. Park a car\n");
    printf("  2. Remove last parked car\n");
    printf("  3. View last parked car\n");
    printf("  4. Display all cars\n");
    printf("  5. Exit\n");
    printf("Choice: ");
}

/* ── Main ─────────────────────────────────────────────── */
int main(void) {
    ParkingLot lot;
    init(&lot);

    int choice;
    char plate[PLATE_LEN];

    do {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("  Enter plate number: ");
                scanf("%9s", plate);
                parkCar(&lot, plate);
                break;

            case 2:
                removeCar(&lot);
                break;

            case 3:
                peekCar(&lot);
                break;

            case 4:
                printf("\n  --- Current Lot ---\n");
                displayLot(&lot);
                break;

            case 5:
                printf("  Goodbye!\n");
                break;

            default:
                printf("  [!] Invalid choice.\n");
        }

    } while (choice != 5);

    return 0;
}



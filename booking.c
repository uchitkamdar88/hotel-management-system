#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "booking.h"
#include "room.h"
#include "customer.h"

// Check unique booking ID
int isBookingIdUnique(int id) {
    FILE *fp = fopen(BOOKING_DATA_PATH, "rb");
    if (!fp) return 1;

    Booking b;
    while (fread(&b, sizeof(Booking), 1, fp)) {
        if (b.booking_id == id) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

// OPTIONAL: Check if customer exists
int customerExists(int id) {
    FILE *fp = fopen(CUSTOMER_DATA_PATH, "rb");
    if (!fp) return 0;

    Customer c;
    while (fread(&c, sizeof(Customer), 1, fp)) {
        if (c.id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Booking function
void bookRoom() {
    Booking b;

    printf("\n--- New Reservation ---\n");

    printf("Enter Booking ID: ");
    scanf("%d", &b.booking_id);

    if (!isBookingIdUnique(b.booking_id)) {
        printf("[Error] Booking ID already exists.\n");
        return;
    }

    printf("Enter Room ID: ");
    scanf("%d", &b.room_id);

    if (checkRoomAvailable(b.room_id) != 1) {
        printf("[Error] Room not available or does not exist.\n");
        return;
    }

    printf("Enter Customer ID: ");
    scanf("%d", &b.customer_id);

    if (!customerExists(b.customer_id)) {
        printf("[Error] Customer does not exist.\n");
        return;
    }

    printf("Enter Check-in Date (DD/MM/YYYY): ");
    scanf("%14s", b.check_in);

    printf("Enter Check-out Date (DD/MM/YYYY): ");
    scanf("%14s", b.check_out);

    FILE *fp = fopen(BOOKING_DATA_PATH, "ab");
    if (!fp) {
        printf("[Error] Unable to open booking file.\n");
        return;
    }

    if (fwrite(&b, sizeof(Booking), 1, fp) == 1) {
        updateRoomAvailability(b.room_id, 0);
        printf("Success: Room %d booked successfully.\n", b.room_id);
    } else {
        printf("[Error] Booking failed.\n");
    }

    fclose(fp);
}

// Checkout function
void checkout() {
    int r_id;
    printf("\n--- Room Checkout ---\n");

    printf("Enter Room ID to release: ");
    scanf("%d", &r_id);

    if (checkRoomAvailable(r_id) == 1) {
        printf("[Error] Room is already free.\n");
        return;
    }

    // Future upgrade: find booking + calculate bill
    updateRoomAvailability(r_id, 1);

    printf("Room %d is now available.\n", r_id);
}
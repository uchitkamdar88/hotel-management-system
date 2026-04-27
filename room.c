#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "room.h"

// Check if Room ID is unique
int isIdUnique(int room_id) {
    FILE *fp = fopen(ROOM_DATA_PATH, "rb");
    if (!fp) return 1; // File doesn't exist → ID is unique

    Room r;
    while (fread(&r, sizeof(Room), 1, fp)) {
        if (r.room_id == room_id) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

// Add new room
void addRoom() {
    Room r;

    printf("Enter Room ID: ");
    scanf("%d", &r.room_id);

    if (!isIdUnique(r.room_id)) {
        printf("[Error] Room ID already exists!\n");
        return;
    }

    FILE *fp = fopen(ROOM_DATA_PATH, "ab");
    if (!fp) {
        printf("[Error] Unable to open file!\n");
        return;
    }

    printf("Enter Room Type: ");
    scanf("%19s", r.type);

    printf("Enter Price: ");
    scanf("%d", &r.price);

    r.isAvailable = 1;

    if (fwrite(&r, sizeof(Room), 1, fp) != 1) {
        printf("[Error] Failed to save room data!\n");
    } else {
        printf("Room added successfully!\n");
    }

    fclose(fp);
}

// View all rooms
void viewRooms() {
    FILE *fp = fopen(ROOM_DATA_PATH, "rb");
    if (!fp) {
        printf("[Info] No room data found.\n");
        return;
    }

    Room r;
    int found = 0;

    while (fread(&r, sizeof(Room), 1, fp)) {
        printf("\nID: %d | Type: %s | Price: %d | %s",
               r.room_id,
               r.type,
               r.price,
               r.isAvailable ? "Available" : "Occupied");
        found = 1;
    }

    if (!found) {
        printf("[Info] No rooms available in system.\n");
    }

    fclose(fp);
}

// Check if room is available
int checkRoomAvailable(int room_id) {
    FILE *fp = fopen(ROOM_DATA_PATH, "rb");
    if (!fp) return 0;

    Room r;
    while (fread(&r, sizeof(Room), 1, fp)) {
        if (r.room_id == room_id) {
            fclose(fp);
            return r.isAvailable;
        }
    }

    fclose(fp);
    return 0; // Room not found
}

// Update availability (0 = booked, 1 = free)
void updateRoomAvailability(int room_id, int status) {
    FILE *fp = fopen(ROOM_DATA_PATH, "rb+");
    if (!fp) {
        printf("[Error] Room file not found!\n");
        return;
    }

    Room r;
    int found = 0;

    while (fread(&r, sizeof(Room), 1, fp)) {
        if (r.room_id == room_id) {
            r.isAvailable = status;
            fseek(fp, -sizeof(Room), SEEK_CUR);
            fwrite(&r, sizeof(Room), 1, fp);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("[Error] Room ID %d not found!\n", room_id);
    }

    fclose(fp);
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "room.h"
#include "customer.h"
#include "booking.h"
#include "auth.h"

/**
 * UI HELPER: Clears the terminal screen based on the operating system.
 */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * UX IMPROVEMENT: Clears the input buffer and waits for user confirmation.
 */
void pauseScreen() {
    printf("\nPress [Enter] to return to the menu...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear any leftover characters
    getchar(); // Wait for actual Enter key press
}

/**
 * UI HELPER: Displays the system branding.
 */
void displayHeader() {
    printf("\n===============================================");
    printf("\n   PREMIER HOTEL MANAGEMENT SYSTEM v2.0");
    printf("\n   Secure Access Terminal - Rajkot Branch");
    printf("\n===============================================\n");
}

/**
 * BOOTSTRAP: Automatically creates an admin account if no user database is found.
 * This prevents system lockout on the first run.
 */
void ensureAdminExists() {
    FILE *fp = fopen(USER_DATA_PATH, "rb");

    if (!fp) {
        printf("\n[SETUP] Initializing system... No user database found.\n");
        printf("[SETUP] Creating default administrator account.\n");

        fp = fopen(USER_DATA_PATH, "wb");
        if (!fp) {
            perror("[FATAL] Error creating user database. Please check 'data/' directory");
            exit(1);
        }

        User admin;
        strncpy(admin.username, "admin", MAX_NAME - 1);
        strncpy(admin.password, "admin123", MAX_NAME - 1);

        if (fwrite(&admin, sizeof(User), 1, fp) == 1) {
            printf("\n[SETUP COMPLETE]\n");
            printf("Temporary Credentials:\n");
            printf(" > Username: admin\n");
            printf(" > Password: admin123\n");
            printf("Please change these immediately using 'Register New Staff'.\n");
        }
        
        fclose(fp);
        pauseScreen();
    } else {
        fclose(fp);
    }
}

/**
 * UI HELPER: Displays the main menu options.
 */
void displayMenu() {
    printf("\n--- MAIN CONTROL PANEL ---\n");
    printf("1. Add New Room\n");
    printf("2. View Room Status\n");
    printf("3. Add New Customer\n");
    printf("4. Book a Room\n");
    printf("5. Process Checkout\n");
    printf("6. Register New Staff Account\n");
    printf("7. Logout and Exit\n");
    printf("\nSelect Option: ");
}

int main() {
    int choice;
    int running = 1;

    clearScreen();
    displayHeader();

    // 1. System Initialization
    ensureAdminExists();

    // 2. Authentication Gate (Security Requirement)
    if (!login()) {
        printf("\n[ALERT] Too many failed attempts. System locking...\n");
        return 1; 
    }

    // 3. Operational Loop
    while(running) {
        clearScreen();
        displayHeader();
        displayMenu();

        // Input validation to prevent infinite loops from non-numeric input
        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid input. Please enter a number (1-7).\n");
            while(getchar() != '\n'); // Flush the buffer
            pauseScreen();
            continue;
        }

        switch(choice) {
            case 1: addRoom(); break;
            case 2: viewRooms(); break;
            case 3: addCustomer(); break;
            case 4: bookRoom(); break;
            case 5: checkout(); break;
            case 6: registerUser(); break;
            case 7: 
                printf("\nSaving state... Terminating session... Goodbye!\n");
                running = 0; 
                break;
            default: 
                printf("\n[Alert] Invalid choice: %d. Please select 1-7.\n", choice);
        }

        if (running) {
            pauseScreen();
        }
    }

    return 0;
}
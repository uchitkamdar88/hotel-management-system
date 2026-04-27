#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "auth.h"

// Check if username already exists
int isUsernameUnique(const char *username) {
    FILE *fp = fopen(USER_DATA_PATH, "rb");
    if (!fp) return 1;

    User u;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (strcmp(u.username, username) == 0) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

// Register new user
void registerUser() {
    User newUser;

    printf("\n--- Create New Staff Account ---\n");

    printf("Set Username: ");
    scanf("%19s", newUser.username);

    if (!isUsernameUnique(newUser.username)) {
        printf("[Error] Username already exists.\n");
        return;
    }

    printf("Set Password: ");
    scanf("%19s", newUser.password);

    // Basic validation
    if (strlen(newUser.password) < 4) {
        printf("[Error] Password must be at least 4 characters.\n");
        return;
    }

    FILE *fp = fopen(USER_DATA_PATH, "ab");
    if (!fp) {
        printf("[Error] Could not access user database.\n");
        return;
    }

    if (fwrite(&newUser, sizeof(User), 1, fp) == 1) {
        printf("Account created successfully!\n");
    } else {
        printf("[Error] Failed to save account.\n");
    }

    fclose(fp);
}

// Login system
int login() {
    char inputUser[MAX_NAME];
    char inputPass[MAX_NAME];
    User storedUser;
    int attempts = 3;

    while (attempts--) {
        printf("\n=============================\n");
        printf("   HOTEL SYSTEM GATEWAY");
        printf("\n=============================\n");

        printf("Username: ");
        scanf("%19s", inputUser);

        printf("Password: ");
        scanf("%19s", inputPass);

        FILE *fp = fopen(USER_DATA_PATH, "rb");
        if (!fp) {
            printf("\n[Alert] No user database found. Please register first.\n");
            return 0;
        }

        int found = 0;

        while (fread(&storedUser, sizeof(User), 1, fp)) {
            if (strcmp(inputUser, storedUser.username) == 0 &&
                strcmp(inputPass, storedUser.password) == 0) {
                found = 1;
                break;
            }
        }

        fclose(fp);

        if (found) {
            printf("\nWelcome, %s! Access Granted.\n", inputUser);
            return 1;
        } else {
            printf("\n[Denial] Invalid credentials. Attempts left: %d\n", attempts);
        }
    }

    printf("\n[LOCKED] Too many failed attempts.\n");
    return 0;
}
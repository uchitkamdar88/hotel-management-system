#ifndef AUTH_H
#define AUTH_H

#define USER_DATA_PATH "data/users.dat"
#define MAX_NAME 20

typedef struct {
    char username[MAX_NAME];
    char password[MAX_NAME];
} User;

int login();           // Authenticates existing users
void registerUser();   // Adds new administrative users
#endif
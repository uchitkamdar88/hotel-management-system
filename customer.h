#ifndef CUSTOMER_H
#define CUSTOMER_H

#define CUSTOMER_DATA_PATH "data/customers.dat"
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 15

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} Customer;

// Professional Function Prototypes
void addCustomer();
int isCustomerUnique(int id);
void viewCustomers(); // Added for administrative visibility
Customer* findCustomerById(int id); // Useful for the booking module

#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "customer.h"

// Check if customer ID is unique
int isCustomerUnique(int id) {
    FILE *fp = fopen(CUSTOMER_DATA_PATH, "rb");
    if (!fp) return 1;

    Customer c;
    while (fread(&c, sizeof(Customer), 1, fp)) {
        if (c.id == id) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

// Validate phone (digits only)
int isValidPhone(char *phone) {
    for (int i = 0; phone[i]; i++) {
        if (!isdigit(phone[i])) return 0;
    }
    return 1;
}

// Add new customer
void addCustomer() {
    Customer c;

    printf("\n--- Register New Customer ---\n");

    printf("Enter ID: ");
    if (scanf("%d", &c.id) != 1) {
        printf("[Error] Invalid ID format.\n");
        while(getchar() != '\n');
        return;
    }

    if (!isCustomerUnique(c.id)) {
        printf("[Error] Customer ID already exists.\n");
        return;
    }

    printf("Enter Name: ");
    while(getchar() != '\n'); // clear buffer
    scanf("%49[^\n]", c.name);

    printf("Enter Phone: ");
    scanf("%14s", c.phone);

    if (!isValidPhone(c.phone)) {
        printf("[Error] Phone must contain digits only.\n");
        return;
    }

    FILE *fp = fopen(CUSTOMER_DATA_PATH, "ab");
    if (!fp) {
        printf("[Error] Unable to open customer file.\n");
        return;
    }

    if (fwrite(&c, sizeof(Customer), 1, fp) == 1) {
        printf("Customer added successfully.\n");
    } else {
        printf("[Error] Failed to save customer data.\n");
    }

    fclose(fp);
}

// View customers
void viewCustomers() {
    FILE *fp = fopen(CUSTOMER_DATA_PATH, "rb");
    if (!fp) {
        printf("[Info] No customer records found.\n");
        return;
    }

    Customer c;
    int found = 0;

    printf("\n%-10s | %-25s | %-15s", "ID", "Name", "Phone");
    printf("\n---------------------------------------------------------");

    while (fread(&c, sizeof(Customer), 1, fp)) {
        printf("\n%-10d | %-25s | %-15s", c.id, c.name, c.phone);
        found = 1;
    }

    if (!found) {
        printf("\n[Info] No customer data available.\n");
    }

    printf("\n");
    fclose(fp);
}
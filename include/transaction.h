#ifndef TRANSACTION_H
#define TRANSACTION_H

#define MAX_DESCRIPTION_LENGTH 100
#define DATE_LENGTH 11
#define HASH_LENGTH 65 // 64 chars for SHA-256 + null terminator

typedef struct Transaction{
    int transaction_id;
    int customer_id;
    double amount;
    char date[DATE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char hash[HASH_LENGTH]; // Store the calculated hash here
} Transaction;

#endif
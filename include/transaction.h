#ifndef TRANSACTION_H
#define TRANSACTION_H

#define MAX_DESCRIPTION_LENGTH 100
#define DATE_LENGTH 11

typedef struct Transaction{
    int transaction_id;
    int customer_id;
    double amount;
    char date[DATE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char hash[65]; // SHA-256 produces 64-character hash + null terminator
} Transaction;

#endif

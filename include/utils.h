#ifndef UTILS_H
#define UTILS_H

#include "transaction.h"

// Function prototypes
void generateTransactionHash(Transaction* transaction);
char* sha256_hash(const char* input);
void getCurrentDate(char* buffer);
void printTransaction(Transaction t);

#endif
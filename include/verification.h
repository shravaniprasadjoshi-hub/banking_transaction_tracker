#ifndef VERIFICATION_H
#define VERIFICATION_H
#include "queue.h"

// verification results
typedef enum {
    VALID, // transaction is valid and untampered
    TAMPERED, // data has been tampered with
    TRANSACTION_NOT_FOUND, // transaction ID not found in queue
    INVALID_PROOF, // Merkle proof verification failed
    INVALID_TRANSACTION // transaction failed business rules
} VerificationResult;

/*
// rules validation results
typedef enum {
    TRANSACTION_VALID,
    INVALID_AMOUNT,
    INVALID_CUSTOMER,
    DUPLICATE_TRANSACTION,
    INVALID_DATE,
    INVALID_DESCRIPTION
} ValidationResult;
 */

// main verification function
VerificationResult verify_transaction_validity(Queue* queue, const char* stored_root, int transaction_id);

// to check integrity
int verify_data_integrity(Queue* queue, const char* stored_merkle_root);

// Merkle proof
VerificationResult verify_transaction_inclusion(Queue* queue, const char* stored_root, int transaction_id);
/*
// to verify rules
ValidationResult validate_transaction_rules(Transaction* trans);
int is_amount_valid(double amount);
int is_customer_valid(int customer_id);
int is_duplicate_transaction(Queue* queue, Transaction* new_trans);
*/
// to find a particular transaction by ID
Transaction* find_transaction_by_id(Queue* queue, int transaction_id);

// for main menu
const char* get_verification_message(VerificationResult result);
void print_verification_result(VerificationResult result);

#endif 

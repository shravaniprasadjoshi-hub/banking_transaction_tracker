#ifndef VERIFICATION_RULES_H
#define VERIFICATION_RULES_H
#include <ctype.h>

#include "queue.h"

typedef enum {
    TRANSACTION_VALID,
    INVALID_AMOUNT,
    INVALID_CUSTOMER,
    DUPLICATE_TRANSACTION,
    INVALID_DATE,
    INVALID_DESCRIPTION
} ValidationResult;

// rules for validation
ValidationResult validate_transaction_rules(Transaction* trans);
int is_amount_valid(double amount);
int is_customer_valid(int customer_id);
int is_duplicate_transaction(Queue* queue, Transaction* trans);

#endif

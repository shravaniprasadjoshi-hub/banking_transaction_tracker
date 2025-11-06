#ifndef VERIFICATION_RULES_H
#define VERIFICATION_RULES_H
#include <ctype.h>

#include "queue.h"
#include "transaction.h"
#include "verification.h"

// rules for validation
int is_amount_valid(double amount);
int is_customer_valid(int customer_id);
int is_duplicate_transaction(Queue* queue, Transaction* trans);

#endif

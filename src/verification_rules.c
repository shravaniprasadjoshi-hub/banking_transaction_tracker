#include "verification_rules.h"
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

ValidationResult validate_transaction_rules(Transaction* trans) 
{
    if (trans == NULL) 
        return INVALID_CUSTOMER;
    
    // rule 1: Valid amount
    if (!is_amount_valid(trans->amount)) 
    {
        return INVALID_AMOUNT;
    }
    
    // rule 2: Valid customer ID
    if (!is_customer_valid(trans->customer_id)) 
    {
        return INVALID_CUSTOMER;
    }
    
    // rule 3: Valid date format
    if (strlen(trans->date) != 10 || 
        trans->date[4] != '-' || 
        trans->date[7] != '-' ||
        ({ 
            char day_str[3] = { trans->date[8], trans->date[9], '\0' };
            char month_str[3] = { trans->date[5], trans->date[6], '\0' };
            int day = atoi(day_str);
            int month = atoi(month_str);
            (day < 1 || day > 31 || month < 1 || month > 12);
        }))
    {
        return INVALID_DATE;
    }
    // checking if date components are numeric
    for (int i = 0; i < 10; i++) 
    {
        if (i != 4 && i != 7 && !isdigit(trans->date[i])) 
        {
            return INVALID_DATE;
        }
    }
    
    return TRANSACTION_VALID;
}

int is_amount_valid(double amount) 
{
    return (amount > 0.0 && amount <= 1000000.0); // a reasonable limit we have defined
}

int is_customer_valid(int customer_id) 
{
    return (customer_id > 0 && customer_id <= 999999);
}

int is_duplicate_transaction(Queue* queue, Transaction* new_trans) 
{
    if (isQueueEmpty(queue)) 
        return 0;
    
    QueueNode* current = queue->front;
    while (current != NULL) 
    {
        Transaction* existing = &(current->data);
        
        // comparing IDs to search for duplicates
        if (existing->transaction_id != new_trans->transaction_id && 
            existing->customer_id == new_trans->customer_id &&
            existing->amount == new_trans->amount &&
            strcmp(existing->date, new_trans->date) == 0 &&
            strcmp(existing->description, new_trans->description) == 0) {
            return 1; // duplicate is found
        }
        current = current->next;
    }
    return 0;
}

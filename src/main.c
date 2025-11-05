#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/queue.h"

Transaction createTransaction(int customer_id, double amount, const char* date, const char* description) {
    Transaction t;
    t.transaction_id = 0;
    t.customer_id = customer_id;
    t.amount = amount;
    strncpy(t.date, date, DATE_LENGTH - 1);
    t.date[DATE_LENGTH - 1] = '\0';
    strncpy(t.description, description, MAX_DESCRIPTION_LENGTH - 1);
    t.description[MAX_DESCRIPTION_LENGTH - 1] = '\0';
    strncpy(t.hash, "pending", 64);
    t.hash[64] = '\0';
    return t;
}

int main() {
    printf("=== BANKING TRANSACTION TRACKER ===\n");
    
    // Create queue
    Queue* queue = createQueue(10);
    
    // Add transactions
    Transaction t1 = createTransaction(1001, 500.0, "2024-01-15", "Salary");
    Transaction t2 = createTransaction(1002, 150.0, "2024-01-15", "ATM Withdrawal");
    Transaction t3 = createTransaction(1003, 200.0, "2024-01-16", "Transfer");
    
    enqueue(queue, t1);
    enqueue(queue, t2);
    enqueue(queue, t3);
    
    // Display all
    displayQueue(queue);
    
    // Display recent
    displayRecentTransactions(queue, 2);
    
    // Test dequeue
    Transaction dequeued;
    if (dequeue(queue, &dequeued)) {
        printf("Dequeued: ID %d, Amount $%.2f\n", dequeued.transaction_id, dequeued.amount);
    }
    
    // Display after dequeue
    displayQueue(queue);
    
    // Clean up
    freeQueue(queue);
    printf("Program completed successfully!\n");
    return 0;
}

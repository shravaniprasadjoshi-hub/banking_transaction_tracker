#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/queue.h"
#include "../include/merkle.h"
#include "../include/verification.h"
#include "../include/verification_rules.h"

// Create a transaction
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

    // Step 1: Create queue
    Queue* queue = createQueue(10);

    // Step 2: Add transactions
    Transaction t1 = createTransaction(1001, 500.0, "2024-01-15", "Salary");
    Transaction t2 = createTransaction(1002, 150.0, "2024-01-15", "ATM Withdrawal");
    Transaction t3 = createTransaction(1003, 200.0, "2024-01-16", "Transfer");

    enqueue(queue, t1);
    enqueue(queue, t2);
    enqueue(queue, t3);

    // Step 3: Display queue
    displayQueue(queue);

    // Step 4: Display recent transactions
    displayRecentTransactions(queue, 2);

    // Step 5: Build merkle tree
    printf("\n=== Building Merkle Tree ===\n");
    MerkleTree* tree = build_merkle_tree(queue);
    if (tree && tree->root) 
    {
        char* root_hash = get_merkle_root(tree);
        printf("Merkle Root: %s\n", root_hash);

        // Step 6: Verify transaction before dequeue
        printf("\n=== Verifying Transaction 1 Before Dequeue ===\n");
        VerificationResult result = verify_transaction_validity(queue, root_hash, 1);
        print_verification_result(result);

        // Step 7: Now dequeue
        Transaction dequeued;
        if (dequeue(queue, &dequeued)) 
        {
            printf("\nDequeued: ID %d, Amount Rs%.2f\n", dequeued.transaction_id, dequeued.amount);
        }

        // Step 8: Display after dequeue
        displayQueue(queue);

        // Cleanup Merkle Tree
        free_merkle_tree(tree->root);
        free(tree);
        free(root_hash);
    } else {
        printf("No transactions to build Merkle Tree.\n");
    }

    // Step 9: Cleanup
    freeQueue(queue);
    printf("\nProgram completed successfully!\n");

    return 0;
}

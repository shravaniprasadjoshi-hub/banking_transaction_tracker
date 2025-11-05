#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/queue.h"
#include "../include/merkle.h"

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

    // Step 5: Test dequeue
    Transaction dequeued;
    if (dequeue(queue, &dequeued)) {
        printf("\nDequeued: ID %d, Amount Rs%.2f\n", dequeued.transaction_id, dequeued.amount);
    }

    // Step 6: Display after dequeue
    displayQueue(queue);

    // Step 7: Build Merkle Tree
    printf("\n=== Building Merkle Tree ===\n");
    MerkleTree* tree = build_merkle_tree(queue);
    if (tree && tree->root) {
        char* root_hash = get_merkle_root(tree);
        printf("Merkle Root: %s\n", root_hash);

        // Step 8: Verify transaction using Merkle proof
        printf("\n=== Verifying Transaction 1 via Merkle Proof ===\n");
        char* proof_path[10];  // Adjust size if needed
        int path_length = 0;

        if (generate_merkle_proof(queue, 1, proof_path, &path_length)) {
            char tx_hash[65];
            calculate_transaction_hash(&t1, tx_hash);

            int verified = validate_merkle_proof(tx_hash, proof_path, path_length, root_hash);
            if (verified)
                printf("✅ Transaction FOUND via Merkle Proof\n");
            else
                printf("❌ Transaction NOT FOUND\n");

            // Free proof path
            for (int i = 0; i < path_length; i++) {
                free(proof_path[i]);
            }
        } else {
            printf("❌ Failed to generate Merkle proof for Transaction 1\n");
        }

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

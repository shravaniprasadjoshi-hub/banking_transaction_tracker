#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/queue.h"
#include "../include/merkle.h"   // 🔹 Added Merkle Tree header

// Function to create a transaction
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

    // 🔹 Step 1: Create queue
    Queue* queue = createQueue(10);

    // 🔹 Step 2: Add transactions
    Transaction t1 = createTransaction(1001, 500.0, "2024-01-15", "Salary");
    Transaction t2 = createTransaction(1002, 150.0, "2024-01-15", "ATM Withdrawal");
    Transaction t3 = createTransaction(1003, 200.0, "2024-01-16", "Transfer");

    enqueue(queue, t1);
    enqueue(queue, t2);
    enqueue(queue, t3);

    // 🔹 Step 3: Display queue
    displayQueue(queue);

    // 🔹 Step 4: Display recent transactions
    displayRecentTransactions(queue, 2);

    // 🔹 Step 5: Test dequeue
    Transaction dequeued;
    if (dequeue(queue, &dequeued)) {
        printf("\nDequeued: ID %d, Amount $%.2f\n", dequeued.transaction_id, dequeued.amount);
    }

    // 🔹 Step 6: Display after dequeue
    displayQueue(queue);

    // =========================================================
    // 🔹 Step 7: Build Merkle Tree for current transactions
    // =========================================================
    printf("\n=== Building Merkle Tree ===\n");

    int count = getQueueSize(queue);
    if (count > 0) {
        Transaction* txList = malloc(count * sizeof(Transaction));

        // Copy all transactions from queue into array
        QueueNode* current = queue->front;
        for (int i = 0; i < count && current != NULL; i++) {
            txList[i] = current->data;
            current = current->next;
        }

        // Build Merkle Tree
        MerkleNode* root = buildMerkleTree(txList, count);

        // Display the Merkle Root
        printf("Merkle Root: %s\n", root->hash);

        // ✅ Verify a transaction inside the tree
        printf("\nVerifying Transaction 1...\n");
        int verified = verifyTransactionInTree(root, txList[0], count);
        if (verified)
            printf("✅ Transaction FOUND in Merkle Tree\n");
        else
            printf("❌ Transaction NOT FOUND\n");

        // Free memory
        freeMerkleTree(root);
        free(txList);
    } else {
        printf("No transactions to build Merkle Tree.\n");
    }

    // 🔹 Step 8: Cleanup
    freeQueue(queue);
    printf("\nProgram completed successfully!\n");

    return 0;
}

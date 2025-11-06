/*
 * =================================================================================
 * main.c - Integration and UI Module (Shloka)
 *
 * This file is the central "brain" of the application. It:
 * 1. Creates the main transaction queue.
 * 2. Manages a "stored_merkle_root" variable to represent the last sealed block.
 * 3. Displays the main user menu.
 * 4. Calls functions from all other modules to perform the requested actions.
 * =================================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Team Header Includes --- */
// Note: These paths assume the Makefile's "-Iinclude" flag is used.
// If compiling manually, you may need "include/queue.h", etc.

#include "queue.h"          // Shriya's Module: Manages the transaction list
#include "merkle.h"         // Shravani's Module: Builds the hash tree
#include "verification.h"   // Shreyashree's Module: Verifies transactions
#include "verification_rules.h" // Shreyashree's Module: Business logic rules
#include "transaction.h"    // Core data structure

#define QUEUE_CAPACITY 100

/* --- Forward Declarations for UI Helper Functions --- */
void display_menu();
void clear_input_buffer();
const char* get_validation_message(ValidationResult res);

void handle_add_transaction(Queue* queue);
void handle_display_transactions(Queue* queue);
void handle_generate_merkle_root(Queue* queue, char** stored_root_ptr);
void handle_verify_transaction(Queue* queue, const char* stored_root);


/*
 * =================================================================================
 * Main Function
 * =================================================================================
 */
int main() {
    // 1. Initialize Shriya's Queue
    Queue* transaction_queue = createQueue(QUEUE_CAPACITY);
    if (!transaction_queue) {
        printf("Fatal Error: Could not create transaction queue!\n");
        return 1;
    }

    // This is our "master" ledger. It's the Merkle Root of the last "block".
    // It starts as NULL, meaning no blocks are sealed.
    char* stored_merkle_root = NULL;

    printf("=== BANKING TRANSACTION TRACKER ===\n");
    printf("Welcome, Bank Manager (Shloka)!\n");

    int choice = 0;
    while (1) {
        display_menu();
        
        // Get user choice
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer(); // Important: clear the '\n' from input

        switch (choice) {
            case 1:
                // --- Integrate Shreyashree (Rules) & Shriya (Queue) ---
                handle_add_transaction(transaction_queue);
                break;
            
            case 2:
                // --- Integrate Shriya (Queue) ---
                handle_display_transactions(transaction_queue);
                break;
            
            case 3:
                // --- Integrate Shravani (Merkle Tree) ---
                handle_generate_merkle_root(transaction_queue, &stored_merkle_root);
                break;
            
            case 4:
                // --- Integrate Shreyashree (Verification) & Shravani (Proofs) ---
                handle_verify_transaction(transaction_queue, stored_merkle_root);
                break;
            
            case 5:
                printf("Shutting down. Freeing all memory...\n");
                
                // Call Shriya's cleanup
                freeQueue(transaction_queue); 
                
                // Clean up our "ledger"
                if (stored_merkle_root) {
                    free(stored_merkle_root);
                }
                
                printf("Goodbye!\n");
                return 0; // Exit program
            
            default:
                printf("Invalid choice. Please select from 1-5.\n");
        }
    }

    return 0; // Should never be reached
}

/*
 * =================================================================================
 * UI Helper Functions
 * =================================================================================
 */

// Displays the main menu
void display_menu() {
    printf("\n--- Main Menu ---\n");
    printf("1. Add customer transaction\n");
    printf("2. Display transactions\n");
    printf("3. Generate transaction block (Seal Merkle Root)\n");
    printf("4. Verify transaction validity\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

// Safely clears the input buffer (e.g., after scanf)
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Helper to turn Shreyashree's ValidationResult enum into a string
const char* get_validation_message(ValidationResult res) {
    switch (res) {
        case TRANSACTION_VALID:     return "Transaction is Valid";
        case INVALID_AMOUNT:        return "Invalid Amount (must be > 0 and <= 1,000,000)";
        case INVALID_CUSTOMER:      return "Invalid Customer ID (must be > 0 and <= 999999)";
        case DUPLICATE_TRANSACTION: return "Duplicate Transaction";
        case INVALID_DATE:          return "Invalid Date (must be YYYY-MM-DD)";
        case INVALID_DESCRIPTION:   return "Invalid Description";
        default:                    return "Unknown Validation Error";
    }
}


/*
 * =================================================================================
 * Menu Option Handlers (Integration Logic)
 * =================================================================================
 */

/**
 * @brief Menu 1: Add Transaction
 * Integrates Shreyashree (Rules) and Shriya (Queue).
 * 1. Gets user input.
 * 2. Validates input using Shreyashree's `validate_transaction_rules`.
 * 3. If valid, enqueues it using Shriya's `enqueue`.
 */
void handle_add_transaction(Queue* queue) {
    if (isQueueFull(queue)) {
        printf("Error: Transaction queue is full. Cannot add more.\n");
        return;
    }

    Transaction new_trans;
    
    // 1. Get user input
    printf("Enter Customer ID: ");
    scanf("%d", &new_trans.customer_id);
    
    printf("Enter Amount: ");
    scanf("%lf", &new_trans.amount);
    
    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%10s", new_trans.date);
    clear_input_buffer(); // clear '\n'
    
    printf("Enter Description: ");
    fgets(new_trans.description, MAX_DESCRIPTION_LENGTH, stdin);
    new_trans.description[strcspn(new_trans.description, "\n")] = 0; // remove trailing newline

    // 2. Call the "Guard" (Shreyashree's module)
    ValidationResult rule_result = validate_transaction_rules(&new_trans);
    
    if (rule_result != TRANSACTION_VALID) {
        printf("\n--- Transaction REJECTED ---\n");
        printf("Reason: %s\n", get_validation_message(rule_result));
        return;
    }

    // 3. Call the "Line" (Shriya's module)
    if (enqueue(queue, new_trans) == 1) { // 1 means success
        // Get the ID that was just auto-assigned by the queue
        int new_id = queue->rear->data.transaction_id;
        printf("\n--- Transaction ACCEPTED ---\n");
        printf("Successfully added Transaction ID: %d\n", new_id);
    } else {
        printf("\nError: Failed to add transaction to queue.\n");
    }
}


/**
 * @brief Menu 2: Display Transactions
 * Integrates Shriya (Queue).
 * 1. Asks user how many to display.
 * 2. Calls either `displayQueue` (for all) or `displayRecentTransactions` (for n).
 */
void handle_display_transactions(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("No transactions to display. The queue is empty.\n");
        return;
    }

    int n;
    printf("How many recent transactions to show? (Enter 0 for ALL): ");
    scanf("%d", &n);
    clear_input_buffer();

    if (n == 0) {
        // Call Shriya's "display all" function
        displayQueue(queue);
    } else {
        // Call Shriya's "display recent" function
        displayRecentTransactions(queue, n);
    }
}


/**
 * @brief Menu 3: Generate Merkle Root
 * Integrates Shravani (Merkle Tree).
 * 1. Calls Shravani's `build_merkle_tree` on the whole queue.
 * 2. Calls Shravani's `get_merkle_root`.
 * 3. Frees the old "master" root and stores the new one.
 */
void handle_generate_merkle_root(Queue* queue, char** stored_root_ptr) {
    if (isQueueEmpty(queue)) {
        printf("Error: Cannot generate Merkle root. No transactions in the queue.\n");
        return;
    }

    printf("Building Merkle Tree from %d transaction(s)...\n", getQueueSize(queue));

    // 1. Call the "Armored Truck" (Shravani's module)
    MerkleTree* tree = build_merkle_tree(queue);
    if (tree == NULL || tree->root == NULL) {
        printf("Error: Failed to build Merkle Tree.\n");
        return;
    }

    // 2. Get the "Serial Number" (Merkle Root)
    char* new_root_hash = get_merkle_root(tree);

    // 3. Update our "Master Ledger"
    if (*stored_root_ptr != NULL) {
        // We are sealing a new block, so we free the *old* root.
        free(*stored_root_ptr);
    }
    *stored_root_ptr = new_root_hash; // This string was strdup'd by get_merkle_root

    printf("\n--- BLOCK GENERATED ---\n");
    printf("All current transactions are now sealed.\n");
    printf("New Merkle Root: %s\n", *stored_root_ptr);

    // 4. Clean up Shravani's tree (we only need the root hash)
    free_merkle_tree(tree->root);
    free(tree);
}


/**
 * @brief Menu 4: Verify Transaction
 * Integrates Shreyashree (Verification).
 * 1. Checks if a block has been sealed (if `stored_root` exists).
 * 2. Asks for a Transaction ID.
 * 3. Calls Shreyashree's *main* function `verify_transaction_validity`.
 * 4. Calls Shreyashree's `print_verification_result`.
 */
void handle_verify_transaction(Queue* queue, const char* stored_root) {
    // 1. We can't verify if we've never sealed a block.
    if (stored_root == NULL) {
        printf("Error: No block has been generated yet.\n");
        printf("Please run Option 3 to generate a block first.\n");
        return;
    }

    int trans_id;
    printf("Enter Transaction ID to verify: ");
    if (scanf("%d", &trans_id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    printf("\n--- Verifying Transaction %d ---\n", trans_id);
    printf("Using Stored Merkle Root: %s\n", stored_root);
    
    // 2. Call the "Auditor" (Shreyashree's main function)
    // This single function does EVERYTHING:
    // - Finds the transaction in the queue (from queue.h)
    // - Checks its business rules (from verification_rules.h)
    // - Re-builds the tree to check data integrity (from merkle.h)
    // - Generates and validates the Merkle proof (from merkle.h)
    VerificationResult result = verify_transaction_validity(queue, stored_root, trans_id);

    printf("\n--- VERIFICATION COMPLETE ---\n");
    
    // 3. Print the final, simple result from Shreyashree's helper
    print_verification_result(result);
}
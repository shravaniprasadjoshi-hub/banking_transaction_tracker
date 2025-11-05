#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "verification.h"
#include "verification_rules.h" 
#include "queue.h"
/#include "merkle.h"

// verify if Merkle root matches - this is for data integrity
int verify_data_integrity(Queue* queue, const char* stored_merkle_root) 
{
    printf("verifying data integrity\n");
    
    // get current Merkle root from the tree builder
    MerkleTree* current_tree = build_merkle_tree(queue);
    char* current_root = get_merkle_root(current_tree);
    
    printf("Stored Root: %s\n", stored_merkle_root);
    printf("Current Root: %s\n", current_root);
    
    int result = (strcmp(stored_merkle_root, current_root) == 0);
    
    free_merkle_tree(current_tree->root);
    free(current_tree);
    
    return result;
}

// verify specific transaction inclusion using Merkle proof
VerificationResult verify_transaction_inclusion(Queue* queue, const char* stored_root, int transaction_id) 
{
    printf("verifying transaction %d inclusion\n", transaction_id);
    
    // 1. first we verify overall data integrity
    if (!verify_data_integrity(queue, stored_root)) 
    {
        return TAMPERED; // if no integrity, then transaction is tampered
    }
    
    // 2. then we check if transaction exists in the queue
    Transaction* target_transaction = find_transaction_by_id(queue, transaction_id);
    if (target_transaction == NULL) 
    {
        return TRANSACTION_NOT_FOUND;
    }
    
    // 3. then we validate transaction against rules
    ValidationResult rule_check = validate_transaction_rules(target_transaction);
    if (rule_check != TRANSACTION_VALID) 
    {
        return INVALID_TRANSACTION;
    }
    
    // 4. we generate and verify Merkle proof (to use functions from member 2)
    char* proof_path[32];
    int path_length = 0;
    
    if (generate_merkle_proof(queue, transaction_id, proof_path, &path_length)) 
    {
        char transaction_hash[65];
        calculate_transaction_hash(target_transaction, transaction_hash);
        
        int proof_valid = validate_merkle_proof(transaction_hash, proof_path, path_length, stored_root);
        
        // free memory of proof_path 
        for (int i = 0; i < path_length; i++) 
        {
            free(proof_path[i]);
        }
        
        if (proof_valid)
            return VALID; 
        else
            return INVALID_PROOF;
    }
    
    return INVALID_PROOF;
}

// transaction validation
VerificationResult verify_transaction_validity(Queue* queue, const char* stored_root, int transaction_id) 
{
    printf("\ntransaction validation\n");
    
    // finding transaction
    Transaction* transaction = find_transaction_by_id(queue, transaction_id);
    if (transaction == NULL) 
    {
        printf("transaction %d not found\n", transaction_id);
        return TRANSACTION_NOT_FOUND;
    }
    
    // checking rules
    printf("1. checking rules");
    ValidationResult rules_result = validate_transaction_rules(transaction);
    if (rules_result != TRANSACTION_VALID) 
    {
        printf("FAILED - business rules invalid\n");
        return INVALID_TRANSACTION;
    }
    printf("PASSED\n");
    
    // checking data integrity
    printf("2. checking data integrity");
    if (!verify_data_integrity(queue, stored_root)) 
    {
        printf("FAILED - transaction data tampered\n");
        return TAMPERED;
    }
    printf("PASSED\n");
    
    // Merkle proof 
    printf("3. verifying Merkle proof");
    char* proof_path[32];
    int path_length = 0;
    
    if (generate_merkle_proof(queue, transaction_id, proof_path, &path_length)) 
    {
        char transaction_hash[65];
        calculate_transaction_hash(transaction, transaction_hash);
        
        int proof_valid = validate_merkle_proof(transaction_hash, proof_path, path_length, stored_root);
        
        // free memory of proof_path 
        for (int i = 0; i < path_length; i++) 
        {
            free(proof_path[i]);
        }
        
        if (proof_valid) 
        {
            printf("PASSED\n");
            printf("ALL CHECKS PASSED - Transaction is valid\n");
            return VALID;
        }
    }
    
    printf("FAILED - Merkle proof invalid\n");
    return INVALID_PROOF;
}

// find transaction by ID in queue
Transaction* find_transaction_by_id(Queue* queue, int transaction_id) 
{
    if (queue == NULL || isQueueEmpty(queue)) 
    {
        return NULL;
    }
    
    QueueNode* current = queue->front;
    while (current != NULL) 
    {
        if (current->data.transaction_id == transaction_id) 
        {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}

// print verification result
void print_verification_result(VerificationResult result) 
{
    switch (result) 
    {
        case VALID:
            printf("transaction is VALID\n");
            break;
        case TAMPERED:
            printf("transaction data TAMPERED\n");
            break;
        case TRANSACTION_NOT_FOUND:
            printf("transaction not found\n");
            break;
        case INVALID_PROOF:
            printf("invalid Merkle proof\n");
            break;
        case INVALID_TRANSACTION:
            printf("invalid transaction rules\n");
            break;
    }
}

// get verification message
const char* get_verification_message(VerificationResult result) 
{
    switch (result) 
    {
        case VALID: 
            return "Valid";
        case TAMPERED: 
            return "Tampered";
        case TRANSACTION_NOT_FOUND: 
            return "Transaction Not Found";
        case INVALID_PROOF: 
            return "Invalid Proof";
        case INVALID_TRANSACTION: 
            return "Invalid Transaction";
        default: 
            return "Unknown";
    }
}

#include "../include/merkle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Simple hash simulation (djb2)
void simpleHash(const char* input, char* output) {
    unsigned long hash = 5381;
    int c;
    while ((c = *input++))
        hash = ((hash << 5) + hash) + c;
    sprintf(output, "%064lx", hash);
}

// Calculate hash for a transaction
void calculate_transaction_hash(Transaction* transaction, char* output_hash) {
    
    if (transaction == NULL || output_hash == NULL) 
        return;
    
    char input[256];
    snprintf(input, sizeof(input), "%d%d%.2f%s%s",
             transaction->transaction_id,
             transaction->customer_id,
             transaction->amount,
             transaction->date,
             transaction->description);
    simpleHash(input, output_hash);
}

// Create a Merkle node
MerkleNode* create_merkle_node(const char* hash) {
    if (hash == NULL) 
        return NULL;
    MerkleNode* node = (MerkleNode*)malloc(sizeof(MerkleNode));
    if (node == NULL) 
        return NULL;
    strncpy(node->hash, hash, 64);
    node->hash[64] = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Build Merkle Tree from Queue
MerkleTree* build_merkle_tree(Queue* queue) {
    if (queue == NULL || isQueueEmpty(queue)) 
    {
        return NULL;
    }
    int count = getQueueSize(queue);
    if (count == 0) 
        return NULL;

    // creating leaf nodes from transactions
    MerkleNode** leaves = (MerkleNode**)malloc(count * sizeof(MerkleNode*));
    if (leaves == NULL) 
        return NULL;
    QueueNode* current = queue->front;
    for (int i = 0; i < count && current != NULL; i++) 
    {
        char hash[65];
        calculate_transaction_hash(&(current->data), hash);
        leaves[i] = create_merkle_node(hash);
        if (leaves[i] == NULL) 
        {
            // cleanup on failure
            for (int j = 0; j < i; j++) 
            {
                free(leaves[j]);
            }
            free(leaves);
            return NULL;
        }
        current = current->next;
    }

    // if only one transaction, that's our root
    if (count == 1) {
        MerkleTree* tree = (MerkleTree*)malloc(sizeof(MerkleTree));
        if (tree == NULL) {
            free(leaves[0]);
            free(leaves);
            return NULL;
        }
        tree->root = leaves[0];
        free(leaves);
        return tree;
    }

    // building tree levels
    int level_size = count;
    MerkleNode** current_level = leaves;
    
    while (level_size > 1) {
        int new_level_size = (level_size + 1) / 2;
        MerkleNode** next_level = (MerkleNode**)malloc(new_level_size * sizeof(MerkleNode*));
        if (next_level == NULL) {
            // Cleanup on failure
            for (int i = 0; i < level_size; i++) {
                if (current_level[i] != NULL) free(current_level[i]);
            }
            free(current_level);
            return NULL;
        }
        
        // building parent nodes
        for (int i = 0; i < level_size; i += 2) {
            if (i + 1 < level_size) 
            {
                // two children - combine their hashes
                char combined[130];
                char new_hash[65];
                snprintf(combined, sizeof(combined), "%s%s", 
                         current_level[i]->hash, current_level[i+1]->hash);
                simpleHash(combined, new_hash);
                
                next_level[i/2] = create_merkle_node(new_hash);
                if (next_level[i/2] != NULL) 
                {
                    next_level[i/2]->left = current_level[i];
                    next_level[i/2]->right = current_level[i+1];
                }
            } 
            else 
            {
                // single child
                next_level[i/2] = create_merkle_node(current_level[i]->hash);
                if (next_level[i/2] != NULL) {
                    next_level[i/2]->left = current_level[i];
                    next_level[i/2]->right = NULL;
                }
            }
        }
        
        // free the old level array 
        if (current_level != leaves) {
            free(current_level);
        }
        
        current_level = next_level;
        level_size = new_level_size;
    }
    
    // creating the tree structure
    MerkleTree* tree = (MerkleTree*)malloc(sizeof(MerkleTree));
    if (tree == NULL) 
    {
        if (current_level[0] != NULL) 
            free(current_level[0]);
        free(current_level);
        return NULL;
    }
    tree->root = current_level[0];
    
    free(current_level);
    return tree;
}

// Get Merkle Root
char* get_merkle_root(MerkleTree* tree) 
{
    if (tree == NULL || tree->root == NULL) {
        return NULL;
    }
    
    char* root_copy = (char*)malloc(65 * sizeof(char));
    if (root_copy == NULL) return NULL;
    
    strncpy(root_copy, tree->root->hash, 64);
    root_copy[64] = '\0';
    
    return root_copy;
}

// Free Merkle Tree
void free_merkle_tree(MerkleNode* root) 
{
    if (root == NULL) 
        return;
    if (root->left != NULL && root->left != root) 
    {
        free_merkle_tree(root->left);
    }
    if (root->right != NULL && root->right != root && root->right != root->left) 
    {
        free_merkle_tree(root->right);
    }
    free(root);
}

// Generate Merkle Proof (returns sibling hashes)
int generate_merkle_proof(Queue* queue, int transaction_id, char* proof_path[], int* path_length) {
    if (queue == NULL || proof_path == NULL || path_length == NULL) 
        return 0;
    *path_length = 0;

    // finding the transaction index
    int target_index = -1;
    int current_index = 0;
    QueueNode* current = queue->front;
    
    while (current != NULL) {
        if (current->data.transaction_id == transaction_id) {
            target_index = current_index;
            break;
        }
        current_index++;
        current = current->next;
    }
    
    if (target_index == -1) 
        return 0; // transaction not found
    
    // building the tree to get the proof
    MerkleTree* tree = build_merkle_tree(queue);
    if (tree == NULL || tree->root == NULL) 
        return 0;
    
    // Generate proof by traversing from leaf to root
    int index = target_index;
    int level_size = getQueueSize(queue);
    
    // temporary nodes for tree traversal
    MerkleNode** current_level = malloc(level_size * sizeof(MerkleNode*));
    if (current_level == NULL) 
    {
        free_merkle_tree(tree->root);
        free(tree);
        return 0;
    }
    
    // building leaf level
    current = queue->front;
    for (int i = 0; i < level_size && current != NULL; i++) 
    {
        char hash[65];
        calculate_transaction_hash(&(current->data), hash);
        current_level[i] = create_merkle_node(hash);
        current = current->next;
    }
    
    // generating proof path
    while (level_size > 1) 
    {
        if (index % 2 == 1) 
        {
            // current node is right child, so left sibling is proof
            proof_path[*path_length] = strdup(current_level[index - 1]->hash);
            (*path_length)++;
        } 
        else if (index + 1 < level_size) 
        {
            // current node is left child, so right sibling is proof
            proof_path[*path_length] = strdup(current_level[index + 1]->hash);
            (*path_length)++;
        }        
        index = index / 2;
        
        // building next level if not at root
        if (level_size > 1) 
        {
            int new_level_size = (level_size + 1) / 2;
            MerkleNode** next_level = malloc(new_level_size * sizeof(MerkleNode*));
            
            for (int i = 0; i < level_size; i += 2) 
            {
                if (i + 1 < level_size) 
                {
                    char combined[130], new_hash[65];
                    snprintf(combined, sizeof(combined), "%s%s", 
                             current_level[i]->hash, current_level[i+1]->hash);
                    simpleHash(combined, new_hash);
                    next_level[i/2] = create_merkle_node(new_hash);
                } 
                else 
                {
                    next_level[i/2] = create_merkle_node(current_level[i]->hash);
                }
            }
            
            // free current level and move to next
            for (int i = 0; i < level_size; i++) 
            {
                free(current_level[i]);
            }
            free(current_level);
            current_level = next_level;
            level_size = new_level_size;
        }
    }
    
    for (int i = 0; i < level_size; i++) 
    {
        free(current_level[i]);
    }
    free(current_level);
    free_merkle_tree(tree->root);
    free(tree);
    
    return 1;
}

// Validate Merkle Proof
int validate_merkle_proof(const char* transaction_hash, char* proof_path[], int path_length, const char* merkle_root) 
{
    if (transaction_hash == NULL || merkle_root == NULL) 
        return 0;
    
    char current_hash[65];
    strcpy(current_hash, transaction_hash);

    for (int i = 0; i < path_length; i++) 
    {
        char combined[130], new_hash[65];
        if (strcmp(current_hash, proof_path[i]) < 0) 
        {
            snprintf(combined, sizeof(combined), "%s%s", current_hash, proof_path[i]);
        } 
        else 
        {
            snprintf(combined, sizeof(combined), "%s%s", proof_path[i], current_hash);
        }
        simpleHash(combined, new_hash);
        strcpy(current_hash, new_hash);
    }
    
    // comparing with the expected root
    return (strcmp(current_hash, merkle_root) == 0);
}

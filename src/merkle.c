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
    char input[256];
    snprintf(input, sizeof(input), "%d%.2f%s%s",
             transaction->customer_id,
             transaction->amount,
             transaction->date,
             transaction->description);
    simpleHash(input, output_hash);
}

// Create a Merkle node
MerkleNode* createMerkleNode(const char* hash) {
    MerkleNode* node = (MerkleNode*)malloc(sizeof(MerkleNode));
    strcpy(node->hash, hash);
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Build Merkle Tree from Queue
MerkleTree* build_merkle_tree(Queue* queue) {
    int count = getQueueSize(queue);
    if (count == 0) return NULL;

    Transaction* txList = malloc(count * sizeof(Transaction));
    QueueNode* current = queue->front;
    for (int i = 0; i < count && current != NULL; i++) {
        txList[i] = current->data;
        current = current->next;
    }

    MerkleNode** nodes = malloc(count * sizeof(MerkleNode*));
    for (int i = 0; i < count; i++) {
        char hash[65];
        calculate_transaction_hash(&txList[i], hash);
        strcpy(txList[i].hash, hash);
        nodes[i] = createMerkleNode(hash);
    }

    int levelCount = count;
    while (levelCount > 1) {
        int newCount = (levelCount + 1) / 2;
        MerkleNode** newNodes = malloc(newCount * sizeof(MerkleNode*));

        for (int i = 0; i < levelCount; i += 2) {
            if (i + 1 == levelCount) {
                newNodes[i / 2] = createMerkleNode(nodes[i]->hash);
                newNodes[i / 2]->left = nodes[i];
                newNodes[i / 2]->right = nodes[i];
            } else {
                char combined[130], combinedHash[65];
                snprintf(combined, sizeof(combined), "%s%s", nodes[i]->hash, nodes[i + 1]->hash);
                simpleHash(combined, combinedHash);
                newNodes[i / 2] = createMerkleNode(combinedHash);
                newNodes[i / 2]->left = nodes[i];
                newNodes[i / 2]->right = nodes[i + 1];
            }
        }

        free(nodes);
        nodes = newNodes;
        levelCount = newCount;
    }

    MerkleTree* tree = malloc(sizeof(MerkleTree));
    tree->root = nodes[0];
    free(nodes);
    free(txList);
    return tree;
}

// Get Merkle Root
char* get_merkle_root(MerkleTree* tree) {
    if (!tree || !tree->root) return NULL;
    return strdup(tree->root->hash);
}

// Free Merkle Tree
void free_merkle_tree(MerkleNode* root) {
    if (!root) return;
    free_merkle_tree(root->left);
    free_merkle_tree(root->right);
    free(root);
}

// Generate Merkle Proof (returns sibling hashes)
int generate_merkle_proof(Queue* queue, int transaction_id, char* proof_path[], int* path_length) {
    int count = getQueueSize(queue);
    if (count == 0 || transaction_id <= 0 || transaction_id > count) return 0;

    Transaction* txList = malloc(count * sizeof(Transaction));
    QueueNode* current = queue->front;
    for (int i = 0; i < count && current != NULL; i++) {
        txList[i] = current->data;
        current = current->next;
    }

    int index = transaction_id - 1;
    MerkleNode** nodes = malloc(count * sizeof(MerkleNode*));
    for (int i = 0; i < count; i++) {
        char hash[65];
        calculate_transaction_hash(&txList[i], hash);
        nodes[i] = createMerkleNode(hash);
    }

    *path_length = 0;
    while (count > 1) {
        int newCount = (count + 1) / 2;
        MerkleNode** newNodes = malloc(newCount * sizeof(MerkleNode*));

        for (int i = 0; i < count; i += 2) {
            char combined[130], combinedHash[65];
            if (i + 1 == count) {
                snprintf(combined, sizeof(combined), "%s%s", nodes[i]->hash, nodes[i]->hash);
                simpleHash(combined, combinedHash);
                newNodes[i / 2] = createMerkleNode(combinedHash);
            } else {
                snprintf(combined, sizeof(combined), "%s%s", nodes[i]->hash, nodes[i + 1]->hash);
                simpleHash(combined, combinedHash);
                newNodes[i / 2] = createMerkleNode(combinedHash);

                if (index == i) {
                    proof_path[*path_length] = strdup(nodes[i + 1]->hash);
                    (*path_length)++;
                } else if (index == i + 1) {
                    proof_path[*path_length] = strdup(nodes[i]->hash);
                    (*path_length)++;
                }
            }
        }

        index /= 2;
        free(nodes);
        nodes = newNodes;
        count = newCount;
    }

    free(nodes);
    free(txList);
    return 1;
}

// Validate Merkle Proof
int validate_merkle_proof(const char* transaction_hash, char* proof_path[], int path_length, const char* merkle_root) {
    char current_hash[65];
    strcpy(current_hash, transaction_hash);

    for (int i = 0; i < path_length; i++) {
        char combined[130], new_hash[65];
        snprintf(combined, sizeof(combined), "%s%s", current_hash, proof_path[i]);
        simpleHash(combined, new_hash);
        strcpy(current_hash, new_hash);
    }

    return strcmp(current_hash, merkle_root) == 0;
}

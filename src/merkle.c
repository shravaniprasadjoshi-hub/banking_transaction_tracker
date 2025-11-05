#include "../include/merkle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 🔹 Simple custom hash simulation (for systems without OpenSSL)
void simpleHash(const char* input, char* output) {
    unsigned long hash = 5381;
    int c;
    while ((c = *input++))
        hash = ((hash << 5) + hash) + c; // djb2 algorithm

    sprintf(output, "%064lx", hash); // fake 64-char hash
}

// 🔹 Create a new Merkle node
MerkleNode* createMerkleNode(const char* hash) {
    MerkleNode* node = (MerkleNode*)malloc(sizeof(MerkleNode));
    strcpy(node->hash, hash);
    node->left = NULL;
    node->right = NULL;
    return node;
}

// 🔹 Build the Merkle tree from transactions
MerkleNode* buildMerkleTree(Transaction* transactions, int count) {
    if (count == 0) return NULL;

    // Create leaf nodes
    MerkleNode** nodes = malloc(count * sizeof(MerkleNode*));
    for (int i = 0; i < count; i++) {
        char input[256];
        snprintf(input, sizeof(input), "%d%.2f%s%s",
                 transactions[i].customer_id,
                 transactions[i].amount,
                 transactions[i].date,
                 transactions[i].description);
        char hash[65];
        simpleHash(input, hash);
        strcpy(transactions[i].hash, hash);  // store in transaction
        nodes[i] = createMerkleNode(hash);
    }

    // Build the tree upward
    int levelCount = count;
    while (levelCount > 1) {
        int newCount = (levelCount + 1) / 2;
        MerkleNode** newNodes = malloc(newCount * sizeof(MerkleNode*));

        for (int i = 0; i < levelCount; i += 2) {
            if (i + 1 == levelCount) {
                // Odd node — duplicate
                newNodes[i / 2] = createMerkleNode(nodes[i]->hash);
                newNodes[i / 2]->left = nodes[i];
                newNodes[i / 2]->right = nodes[i];
            } else {
                char combined[130];
                snprintf(combined, sizeof(combined), "%s%s", nodes[i]->hash, nodes[i + 1]->hash);
                char combinedHash[65];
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

    MerkleNode* root = nodes[0];
    free(nodes);
    return root;
}

// 🔹 Calculate the Merkle root
char* _calculateMerkleRoot(Transaction* transactions, int count) {
    MerkleNode* root = buildMerkleTree(transactions, count);
    char* result = NULL;
    if (root) {
        result = strdup(root->hash);
        freeMerkleTree(root);
    }
    return result;
}

// 🔹 Free allocated memory
void freeMerkleTree(MerkleNode* root) {
    if (!root) return;
    freeMerkleTree(root->left);
    freeMerkleTree(root->right);
    free(root);
}

// 🔹 Verify if a transaction is in the tree
int verifyTransactionInTree(MerkleNode* root, Transaction transaction, int totalTransactions) {
    if (!root) return 0;

    char input[256], hash[65];
    snprintf(input, sizeof(input), "%d%.2f%s%s",
             transaction.customer_id,
             transaction.amount,
             transaction.date,
             transaction.description);
    simpleHash(input, hash);

    // Traverse to check match
    if (strcmp(root->hash, hash) == 0)
        return 1;
    if (root->left && verifyTransactionInTree(root->left, transaction, totalTransactions))
        return 1;
    if (root->right && verifyTransactionInTree(root->right, transaction, totalTransactions))
        return 1;

    return 0;
}

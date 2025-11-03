#ifndef MERKLE_H
#define MERKLE_H

#include "transaction.h"

typedef struct MerkleNode {
    char hash[65];
    struct MerkleNode* left;
    struct MerkleNode* right;
} MerkleNode;

// Function prototypes
MerkleNode* buildMerkleTree(Transaction* transactions, int count);
char* calculateMerkleRoot(Transaction* transactions, int count);
void freeMerkleTree(MerkleNode* root);
int verifyTransactionInTree(MerkleNode* root, Transaction transaction, int totalTransactions);

#endif
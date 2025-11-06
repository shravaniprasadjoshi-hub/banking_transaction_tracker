#ifndef MERKLE_H
#define MERKLE_H

#include "transaction.h"
#include "queue.h"

typedef struct MerkleNode {
    char hash[65];
    struct MerkleNode* left;
    struct MerkleNode* right;
} MerkleNode;

typedef struct MerkleTree {
    MerkleNode* root;
    int leaf_count;
} MerkleTree;

// Core Merkle functions
MerkleTree* build_merkle_tree(Queue* queue);
char* get_merkle_root(MerkleTree* tree);
void free_merkle_tree(MerkleNode* root);
void calculate_transaction_hash(Transaction* transaction, char* output_hash);

// Merkle proof functions
int generate_merkle_proof(Queue* queue, int transaction_id, char* proof_path[], int* path_length);
int validate_merkle_proof(const char* transaction_hash, char* proof_path[], int path_length, const char* merkle_root);

#endif

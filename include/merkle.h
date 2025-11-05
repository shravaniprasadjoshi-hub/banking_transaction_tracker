#ifndef MERKLE_H
#define MERKLE_H

#include "transaction.h"
#include "queue.h"
#include <math.h> // Needed for ceil(log2) in Merkle logic

// --- Merkle Tree Data Structures ---

typedef struct MerkleNode {
    char hash[HASH_LENGTH];
    struct MerkleNode* left;
    struct MerkleNode* right;
} MerkleNode;

// MerkleTree structure required for efficient proof generation (Member 2)
typedef struct MerkleTree {
    MerkleNode* root;
    MerkleNode** leaves; // Array of pointers to leaf nodes
    int count;           // Total number of leaves
} MerkleTree;

// --- REQUIRED functions (Member 2) ---

// 1. Builds the Merkle Tree and returns the full structure
MerkleTree* build_merkle_tree(Queue* queue);

// 2. Extracts and returns the hash of the root node
char* get_merkle_root(MerkleTree* tree);

// 3. Frees all nodes in the Merkle Tree
void free_merkle_tree(MerkleNode* root); 

// 4. Calculates the hash of a single transaction (used by build_merkle_tree)
void calculate_transaction_hash(Transaction* transaction, char* output_hash);

// --- REQUIRED for Merkle proofs (Member 3 Interface) ---

// 5. Generates the list of sibling hashes (Proof)
int generate_merkle_proof(Queue* queue, int transaction_id, char** proof_path, int* path_length);

// 6. Validates the proof against the root
int validate_merkle_proof(const char* transaction_hash, char** proof_path, int path_length, const char* merkle_root);

#endif
# Banking Transaction Tracking System

## Project Overview  
This project implements a simplified blockchain transaction processing system divided into four major modules using Queue and Merkle Tree:
1. **Transaction Queue Implementation**  
2. **Merkle Tree Construction**  
3. **Transaction Validity Verification**  
4. **Integration and User Interface**

Each module is designed for clarity and modularity to allow independent development and easy integration.

---

## Modules Description

### 1. Transaction Queue  
- Implements a queue data structure to hold incoming transactions.  
- Supports enqueue, dequeue, and display operations.  
- Provides an interface for receiving transactions from users or other modules.

### 2. Merkle Tree  
- Constructs a Merkle (hash) tree from transactions.  
- Calculates cryptographic hash values and the Merkle root.  
- Provides Merkle proof generation for transaction validation.

### 3. Transaction Validity  
- Validates transactions based on predefined rules.  
- Verifies inclusion of transactions using Merkle proofs.  
- Ensures only valid transactions proceed for block creation.

### 4. Integration and UI  
- Manages the overall workflow between the queue, Merkle tree, and validation modules.  
- Implements a user-friendly interface for transaction inputs and status display.  
- Coordinates data flow and module interaction.

---

## Getting Started

### Compilation  
Compile all modules together using:  
```
gcc main.c transaction_queue.c merkle_tree.c transaction_validity.c -o blockchain_app
```

### Running  
Run the executable and follow prompts to input transactions and view validation status.

---

## Development Workflow

- Modules are developed independently with clear input/output statements.  
- Mocks and stubs are used for early integration testing.  
- Incremental integration is recommended to verify module interactions.

---

## Notes

- The project currently supports basic transaction validation and simple queue management.  

---

## Authors  
- Shriya (responsible for Transaction Queue)
- Shravani (responsible for Merkle Tree)  
- Shreyashree (responsible for Transaction Validity)  
- Shloka (responsible for Integration and UI)

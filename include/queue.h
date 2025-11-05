#ifndef QUEUE_H
#define QUEUE_H

#include "transaction.h"

typedef struct QueueNode {
    Transaction data;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
    int size;
    int capacity;
    int transaction_counter;  // ✅ Auto-assign transaction IDs
} Queue;

// Function prototypes
Queue* createQueue(int capacity);
int enqueue(Queue* queue, Transaction transaction);
int dequeue(Queue* queue, Transaction* transaction);
void displayQueue(Queue* queue);
void displayRecentTransactions(Queue* queue, int n);
int getQueueSize(Queue* queue);
int isQueueEmpty(Queue* queue);
int isQueueFull(Queue* queue);
void freeQueue(Queue* queue);
Transaction* getTransactionAt(Queue* queue, int index);  // ✅ Needed for Merkle proof

#endif

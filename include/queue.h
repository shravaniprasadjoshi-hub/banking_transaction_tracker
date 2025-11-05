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
    int capacity;              // Maximum capacity if needed
    int transaction_counter;   // ✅ Added field to auto-assign transaction IDs
} Queue;

// Function prototypes
Queue* createQueue(int capacity);
int enqueue(Queue* queue, Transaction transaction);
int dequeue(Queue* queue, Transaction* transaction);
void displayQueue(Queue* queue);                    // ✅ Add this (used in main.c)
void displayRecentTransactions(Queue* queue, int n);
int getQueueSize(Queue* queue);                     // ✅ Add this (used in main.c)
int isQueueEmpty(Queue* queue);
int isQueueFull(Queue* queue);
void freeQueue(Queue* queue);

#endif

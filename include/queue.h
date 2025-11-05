#ifndef QUEUE_H
#define QUEUE_H

#include "transaction.h"

typedef struct QueueNode {
    Transaction data;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue{
    QueueNode* front;
    QueueNode* rear;
    int size;
    int capacity; // maximum capacity if needed
} Queue;

// Function prototypes
Queue* createQueue(int capacity);
int enqueue(Queue* queue, Transaction transaction);
int dequeue(Queue* queue, Transaction* transaction);
void displayRecentTransactions(Queue* queue, int n);
int isQueueEmpty(Queue* queue);
int isQueueFull(Queue* queue);
void freeQueue(Queue* queue);

#endif

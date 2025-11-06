#include "../include/queue.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (queue == NULL) return NULL;
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    queue->capacity = capacity;
    queue->transaction_counter = 1;
    return queue;
}

void freeQueue(Queue* queue) {
    if (queue == NULL) return;
    Transaction temp;
    while (!isQueueEmpty(queue)) {
        dequeue(queue, &temp);
    }
    free(queue);
}

int enqueue(Queue* queue, Transaction transaction) {
    if (queue == NULL || isQueueFull(queue)) return 0;
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) return 0;
    transaction.transaction_id = queue->transaction_counter++;
    newNode->data = transaction;
    newNode->next = NULL;
    if (isQueueEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    return 1;
}

int dequeue(Queue* queue, Transaction* transaction) {
    if (queue == NULL || isQueueEmpty(queue)) return 0;
    QueueNode* temp = queue->front;
    *transaction = temp->data;
    queue->front = queue->front->next;
    if (queue->front == NULL) queue->rear = NULL;
    free(temp);
    queue->size--;
    return 1;
}

int isQueueEmpty(Queue* queue) {
    return (queue == NULL || queue->front == NULL);
}

int isQueueFull(Queue* queue) {
    if (queue == NULL) return 1;
    if (queue->capacity == 0) return 0;
    return (queue->size >= queue->capacity);
}

int getQueueSize(Queue* queue) {
    if (queue == NULL) return 0;
    return queue->size;
}

void displayQueue(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    printf("\n=== ALL TRANSACTIONS ===\n");
    printf("| ID | Customer ID | Amount    | Date       | Description\n");
    printf("|----|-------------|-----------|------------|------------\n");

    QueueNode* current = queue->front;
    while (current != NULL) {
        Transaction t = current->data;
        printf("| %2d | %10d | Rs%8.2f | %-10s | %-30s |\n",
               t.transaction_id, t.customer_id, t.amount, t.date, t.description);
        current = current->next;
    }
}

void displayRecentTransactions(Queue* queue, int n) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    if (n > queue->size) n = queue->size;
    printf("\n=== LAST %d TRANSACTIONS ===\n", n);
    printf("| ID | Customer ID | Amount    | Date       | Description\n");
    printf("|----|-------------|-----------|------------|------------\n");
    int total = queue->size;
    int start_index = total - n;
    int current_index = 0;
    QueueNode* current = queue->front;
    while (current != NULL) {
        if (current_index >= start_index) {
            Transaction t = current->data;
            printf("| %2d | %10d | Rs%8.2f | %-10s | %-30s |\n",
                   t.transaction_id, t.customer_id, t.amount, t.date, t.description);
        }
        current_index++;
        current = current->next;
    }
}

Transaction* getTransactionAt(Queue* queue, int index) {
    if (isQueueEmpty(queue) || index < 0 || index >= queue->size) return NULL;
    QueueNode* current = queue->front;
    int current_index = 0;
    while (current != NULL && current_index < index) {
        current = current->next;
        current_index++;
    }
    return (current != NULL) ? &(current->data) : NULL;
}


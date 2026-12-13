#include <stdio.h>
#include <stdlib.h>
#include "queue.h"


void initQueue(Queue * q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(Queue *q, int value){
    Node * newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        return;
    }
    newNode->data = value;
    newNode->next = NULL;
    if (q->rear == NULL){
        q->front = newNode;
        q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;   
}

void printQueue(Queue *q){
    Node * current = q->front;
    while (current != NULL){
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void freeQueue(Queue *q){
    if (q == NULL) {
        return;
    }
    Node *temp = q->front;
    while (temp != NULL) {
        Node *nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }
    q->front = NULL;
    q->rear = NULL;
}
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"


void initQueue(Queue * q) {
    q->front = NULL;
    q->rear = NULL;
}

int push_back(Queue *q, int value){
    Node * newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        return 0; // не удалось выделить память
    }
    newNode->data = value;
    newNode->next = NULL;
    if (q->rear == NULL){
        q->front = newNode;
        q->rear = newNode;
        return 1;
    }
    q->rear->next = newNode;
    q->rear = newNode;   
    return 1;
}

int pop_front(Queue *q, int *value){
    if (q == NULL || q->front == NULL){
        return 0;
    }
    Node *temp = q->front;
    *value = temp->data;
    q->front = q->front->next;
    if (q->front == NULL){
        q->rear = NULL;
    }
    free(temp);
    return 1;
}

void freeQueue(Queue *q){
    int temp;
    while (pop_front(q, &temp));
}
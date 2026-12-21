#ifndef QUEUE_H
#define QUEUE_H

typedef struct Node {
    int data;
    struct Node * next;
} Node;

typedef struct Queue {
    Node * front;
    Node * rear;
} Queue;


void initQueue(Queue * q);
void push_back(Queue *q, int value);
int pop_front(Queue *q, int *value);
void printQueue(Queue *q);
void freeQueue(Queue *q);


#endif
#include "file.h"



void writeQueue(FILE *file, Queue *q){
    Node *current = q->front;
    while (current != NULL){
        fprintf(file, "%d ", current->data);
        current = current->next;
    } 
    fprintf(file, "\n");
}
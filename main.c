#include <stdio.h>
#include "queue.h"

int main(){
    Queue q;
    initQueue(&q);
    if (q.front == NULL && q.rear == NULL){
        printf("Queue is empty\n");
    }
    enqueue(&q, 8); enqueue(&q, 3); enqueue(&q, 12); enqueue(&q, 1); enqueue(&q, 7);
    printQueue(&q); printQueue(&q);

    freeQueue(&q);
    if (q.front == NULL && q.rear == NULL){
        printf("Queue is empty\n");
    }
    enqueue(&q, 25); enqueue(&q, 50);
    printQueue(&q);
    return 0;
}
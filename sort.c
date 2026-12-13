#include "sort.h"
#include <stddef.h>

void selectionSort(Queue *q){
    Node *current = q->front;
    while (current != NULL && current->next != NULL){
        Node *min = current;
        Node *search = current->next;
        while (search != NULL){
            if (search->data < min->data){
                min = search;    
            }
            search = search->next;
        }
        if (min != current){
            int temp = current->data;
            current->data = min->data;
            min->data = temp;
        }
        
        
        current = current->next;

    }
}
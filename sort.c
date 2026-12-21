#include "sort.h"
#include <stddef.h>


void selectionSort(Queue *q){
    Queue temp, sorted;
    initQueue(&temp);
    initQueue(&sorted);
    int min, value;
    while (pop_front(q, &min)){
        while (pop_front(q, &value)){
            if (value < min){
                push_back(&temp, min);
                min = value;
            } else {
                push_back(&temp, value);
            }
        }
        push_back(&sorted, min);
        while (pop_front(&temp, &value)){
            push_back(q, value);
        }
    }
    while (pop_front(&sorted, &value)){
        push_back(q, value);
    }
}

void quickSort(Queue *q){
    Queue less, equal, greater;
    initQueue(&less);
    initQueue(&equal);
    initQueue(&greater);
    int pivot, value;
    if (!pop_front(q, &pivot)){
        return;
    }

    push_back(&equal, pivot);
    while (pop_front(q, &value)){
        if (value < pivot){
            push_back(&less, value);
        } else if (value == pivot){
            push_back(&equal, value);
        } else {
            push_back(&greater, value);
        }
    }
    quickSort(&less);
    quickSort(&greater);
    while (pop_front(&less, &value)){
        push_back(q, value);
    }
    while (pop_front(&equal, &value)){
        push_back(q, value);
    }
    while (pop_front(&greater, &value)){
        push_back(q, value);
    }
}
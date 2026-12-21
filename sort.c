#include "sort.h"
#include <stddef.h>

int selectionSort(Queue *q) {
    Queue temp, sorted;
    initQueue(&temp);
    initQueue(&sorted);
    int min, value;
    while (pop_front(q, &min)) {
        while (pop_front(q, &value)) {
            if (value < min) {
                if (!push_back(&temp, min)) {
                    freeQueue(&temp);
                    freeQueue(&sorted);
                    return 0; // не удалось выделить память
                }
                min = value;
            } else {
                if (!push_back(&temp, value)) {
                    freeQueue(&temp);
                    freeQueue(&sorted);
                    return 0; // не удалось выделить память
                }
            }
        }
        if (!push_back(&sorted, min)) {
            freeQueue(&temp);
            freeQueue(&sorted);
            return 0; // не удалось выделить память
        }
        while (pop_front(&temp, &value)) {
            if (!push_back(q, value)) {
                freeQueue(&temp);
                freeQueue(&sorted);
                return 0; // не удалось выделить память
            }
        }
    }
    while (pop_front(&sorted, &value)) {
        if (!push_back(q, value)) {
            freeQueue(&temp);
            freeQueue(&sorted);
            return 0; // не удалось выделить память
        }
    }
    return 1; // сортировка выполнена успешно
}

int quickSort(Queue *q) {
    Queue less, equal, greater;
    initQueue(&less);
    initQueue(&equal);
    initQueue(&greater);
    int pivot, value;
    if (!pop_front(q, &pivot)) {
        return 1;
    }

    if (!push_back(&equal, pivot)) {
        freeQueue(&less);
        freeQueue(&equal);
        freeQueue(&greater);
        return 0; // не удалось выделить память
    }
    while (pop_front(q, &value)) {
        if (value < pivot) {
            if (!push_back(&less, value)) {
                freeQueue(&less);
                freeQueue(&equal);
                freeQueue(&greater);
                return 0; // не удалось выделить память
            }
        } else if (value == pivot) {
            if (!push_back(&equal, value)) {
                freeQueue(&less);
                freeQueue(&equal);
                freeQueue(&greater);
                return 0; // не удалось выделить память
            }
        } else {
            if (!push_back(&greater, value)) {
                freeQueue(&less);
                freeQueue(&equal);
                freeQueue(&greater);
                return 0; // не удалось выделить память
            }
        }
    }
    if (!quickSort(&less)) {
        freeQueue(&less);
        freeQueue(&equal);
        freeQueue(&greater);
        return 0;
    }
    if (!quickSort(&greater)) {
        freeQueue(&less);
        freeQueue(&equal);
        freeQueue(&greater);
        return 0;
    }
    while (pop_front(&less, &value)) {
        if (!push_back(q, value)) {
            freeQueue(&less);
            freeQueue(&equal);
            freeQueue(&greater);
            return 0; // не удалось выделить память
        }
    }
    while (pop_front(&equal, &value)) {
        if (!push_back(q, value)) {
            freeQueue(&less);
            freeQueue(&equal);
            freeQueue(&greater);
            return 0; // не удалось выделить память
        }
    }
    while (pop_front(&greater, &value)) {
        if (!push_back(q, value)) {
            freeQueue(&less);
            freeQueue(&equal);
            freeQueue(&greater);
            return 0; // не удалось выделить память
        }
    }
    return 1; // сортировка выполнена успешно
}

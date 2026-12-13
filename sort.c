#include "sort.h"
#include <stddef.h>

static void swap(Node *a, Node *b){
    if (a == NULL || b == NULL){
        return;
    }
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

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
            swap(current, min);
        } 
        current = current->next;
    }
}

static Node *getPrevious(Node *start, Node *target){
    if (target == NULL){
        return NULL;
    }
    Node *current = start;
    while (current != NULL){
        if (current->next == target){
            return current;
        }
        current = current->next;
        
    }
    return NULL;
}

static Node *getMiddle(Node *start, Node *end){
    if (start == NULL || end == NULL){
        return NULL;
    }
    Node *slow = start;
    Node *fast = start;
    while (fast != end && fast->next != end){
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

static Node *partition(Node *start, Node *end){
    int pivot = getMiddle(start, end)->data;
    Node *left = start; 
    Node *right = end;
    while(1){
        while (left->data < pivot){
            left = left->next;
        }
        while (right->data > pivot){
            right = getPrevious(start, right);
        }

        if(left == right || right->next == left){
            return right;
        } else {
            swap(left, right);
            left = left->next;
            right = getPrevious(start, right);
        }
    }
}

static void quickSortRecursive(Node *start, Node *end){
    if (start == NULL || end == NULL || start == end){
        return;
    }
    Node *pivot = partition(start, end);
    quickSortRecursive(start, pivot);
    quickSortRecursive(pivot->next, end);
}

void quickSort(Queue *q){
    if (q == NULL || q->front == NULL){
        return;
    }

    quickSortRecursive(q->front, q->rear);
}
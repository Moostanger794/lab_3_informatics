#include <stdio.h>
#include <time.h>
#include "queue.h"
#include "sort.h"

int main(){
    for (int i = 1000; i <= 10000; i+=1000){
        char filename[20];
        sprintf(filename, "test_%d.txt", i);
        FILE *file = fopen(filename, "r");
        if (file == NULL){
            return 1;
        }
        Queue q1, q2;
        initQueue(&q1);
        initQueue(&q2);
        int value;
        while (fscanf(file, "%d", &value) == 1){
            push_back(&q1, value);
            push_back(&q2, value);
        }
        fclose(file);
        clock_t start = clock();
        selectionSort(&q1);
        clock_t end = clock();
        double selectionTime = (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();
        quickSort(&q2);
        end = clock();
        double quickTime = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Размер: %d, Время сортировки выбором: %.6f секунд, Время быстрой сортировки: %.6f секунд\n", i, selectionTime, quickTime);

        freeQueue(&q1);
        freeQueue(&q2);
    }
}
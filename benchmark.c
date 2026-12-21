#include <stdio.h>
#include <time.h>
#include "queue.h"
#include "sort.h"

int main(){
    int repeat = 20;
    FILE *results = fopen("results.csv", "w");
    if (results == NULL){
        return 1;
    }
    fprintf(results, "Количество элементов;Прямой выбор;Быстрая сортировка\n");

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
        }
        fclose(file);
        clock_t start = clock();
        selectionSort(&q1);
        clock_t end = clock();
        double selectionTime = (double)(end - start) / CLOCKS_PER_SEC;

        double totalTime = 0;
        for (int k = 0; k < repeat; ++k){
            file = fopen(filename, "r");
            initQueue(&q2);
            if (file == NULL){
                return 1;
            }
            while (fscanf(file, "%d", &value) == 1){
                push_back(&q2, value);
            }
            fclose(file);

                
            start = clock();
            quickSort(&q2);
            end = clock();
            totalTime += (double)(end - start) / CLOCKS_PER_SEC;

            freeQueue(&q2);
        }
        double averageQuickTime = totalTime / repeat;

        fprintf(results, "%d;%.6f;%.6f\n", i, selectionTime, averageQuickTime);

        freeQueue(&q1);
    }
    fclose(results);
}
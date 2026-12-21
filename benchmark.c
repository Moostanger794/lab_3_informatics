#include <stdio.h>
#include <time.h>
#include <windows.h>
#include "queue.h"
#include "sort.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int repeat = 20;
    FILE *results = fopen("results.csv", "w");
    if (results == NULL) {
        return 1;
    }
    fprintf(results, "Количество элементов;Прямой выбор;Быстрая сортировка\n");


    for (int i = 1; i <= 1200; i++) {
        char filename[20];
        sprintf(filename, "test_%d.txt", i);
        FILE *file = fopen(filename, "r");
        if (file == NULL) {
            fclose(results);
            return 1;
        }
        Queue q1, q2;
        initQueue(&q1);
        initQueue(&q2);
        int value;
        while (fscanf(file, "%d", &value) == 1) {
            if (!push_back(&q1, value)) {
                printf("Ошибка выделения памяти\n");
                freeQueue(&q1);
                fclose(file);
                fclose(results);
                return 1;
            }
        }
        fclose(file);
        clock_t start = clock();
        if (!selectionSort(&q1)) {
            printf("Ошибка выделения памяти при сортировке\n");
            freeQueue(&q1);
            fclose(results);
            return 1;
        }
        clock_t end = clock();
        double selectionTime = (double)(end - start) / CLOCKS_PER_SEC;

        double totalTime = 0;
        for (int k = 0; k < repeat; ++k) {
            file = fopen(filename, "r");
            initQueue(&q2);
            if (file == NULL) {
                freeQueue(&q1);
                fclose(results);
                return 1;
            }
            while (fscanf(file, "%d", &value) == 1) {
                if (!push_back(&q2, value)) {
                    printf("Ошибка выделения памяти\n");
                    freeQueue(&q2);
                    freeQueue(&q1);
                    fclose(file);
                    fclose(results);
                    return 1;
                }
            }
            fclose(file);

            start = clock();
            if (!quickSort(&q2)) {
                printf("Ошибка выделения памяти при сортировке\n");
                freeQueue(&q2);
                freeQueue(&q1);
                fclose(results);
                return 1;
            }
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

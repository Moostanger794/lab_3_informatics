#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "queue.h"
#include "parser.h"
#include "sort.h"
#include "file.h"




int main(int argc, char *argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    if (argc == 3 && strcmp(argv[1], "--file") == 0){
        printf("Чтение из файла: %s\n", argv[2]);
        return readFile(argv[2]);
    }
    if (argc != 1) {
        printf("Использование: %s [--file filename]\n", argv[0]);
        return 1;
    }
    char answer[16];
    do{
        Queue q;
        initQueue(&q);
        

        char input[1024];
        printf("Введите числа: ");
        if(fgets(input, sizeof(input), stdin) == NULL){
            printf("Ошибка при чтении ввода.\n");
            return 1;
        }

        parseInput(input, &q);
        FILE *file = fopen("result.txt", "w");
        if (file == NULL) {
            printf("Не удалось открыть файл для записи.\n");
            freeQueue(&q);
            return 1;
        }
        
        printf("Очередь до сортировки: ");
        Queue temp;
        initQueue(&temp);
        int value;
        while (pop_front(&q, &value)) {
            fprintf(file, "%d ", value);
            printf("%d ", value);
            push_back(&temp, value);
        }
        printf("\n");
        fprintf(file, "\n");
        while (pop_front(&temp, &value)) {
            push_back(&q, value);
        }
        selectionSort(&q);
        printf("Очередь после сортировки: ");
        while (pop_front(&q, &value)) {
            printf("%d ", value);
            fprintf(file, "%d ", value);
        }
        printf("\n");
        fprintf(file, "\n");
        fclose(file);
        printf("Хотите продолжить? (+/-): ");
        if (fgets(answer, sizeof(answer), stdin) == NULL) {
            break;
        }
        
    } while(answer[0] == '+');
    return 0;
}

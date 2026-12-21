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

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        printf("Чтение из файла: %s\n", argv[2]);
        FILE *file = openFile(argv[2]);
        if (file == NULL) {
            printf("Не удалось открыть файл: %s\n", argv[2]);
            return 1;
        }
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%s", buffer);
        }
        fclose(file);
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--help") == 0){
        printf("Программа сортировки целых чисел\n");
        printf("Запуск: lab3.exe\n");
        printf("Чтение файла: lab3.exe --file filename\n");
        printf("Справка: lab3.exe --help");
        return 0;
    }
    if (argc != 1) {
        printf("Использование: %s [--file filename]\n", argv[0]);
        return 1;
    }
    char answer[16];
    do {
        Queue q;
        initQueue(&q);

        char input[1024];
        printf("Введите числа: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Ошибка при чтении ввода.\n");
            return 1;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            printf("Слишком длинная строка ввода\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            answer[0] = '+';
            continue;
        }

        int count;
        int errors = parseInput(input, &q, &count);
        if (errors == -1) {
            printf("Ошибка выделения памяти\n");
            freeQueue(&q);
            return 1;
        }
        if (errors > 0) {
            printf("Количество ошибок при вводе: %d\n", errors);
        }
        if (count == 0) {
            printf("Нет корректных чисел для сортировки.\n");
            answer[0] = '+';
            continue;
        }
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
            if (!push_back(&temp, value)) {
                printf("Ошибка выделения памяти\n");
                freeQueue(&q);
                freeQueue(&temp);
                fclose(file);
                return 1;
            }
        }
        printf("\n");
        fprintf(file, "\n");
        while (pop_front(&temp, &value)) {
            if (!push_back(&q, value)) {
                printf("Ошибка выделения памяти\n");
                freeQueue(&q);
                freeQueue(&temp);
                fclose(file);
                return 1;
            }
        }
        if (!selectionSort(&q)) {
            printf("Ошибка выделения памяти при сортировке\n");
            freeQueue(&q);
            fclose(file);
            return 1;
        }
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

    } while (answer[0] == '+');
    return 0;
}

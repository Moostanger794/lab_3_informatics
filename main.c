#include <stdio.h>
#include <windows.h>
#include <errno.h>
#include <limits.h>
#include "queue.h"
#include "parser.h"
#include "sort.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Queue q;
    initQueue(&q);
    

    char input[1024];
    printf("Введите числа: ");
    if(fgets(input, sizeof(input), stdin) == NULL){
        printf("Ошибка при чтении ввода.\n");
        return 1;
    }

    parseInput(input, &q);
    printf("Очередь до сортировки: ");
    printQueue(&q);
    selectionSort(&q);
    printf("Очередь после сортировки: ");
    printQueue(&q);
    freeQueue(&q);
    return 0;
}

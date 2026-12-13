#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "parser.h"

void parseInput(char *input, Queue *q){
    char *token = strtok(input, " \n\t");
    while(token != NULL){
        char *end;
        errno = 0;
        long value = strtol(token, &end, 10);
        if(*end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX){
            printf("Ошибка: '%s' не является допустимым числом.\n", token);
        } else {
            enqueue(q, (int)value);
        }
        token = strtok(NULL, " \n\t");
    }
}
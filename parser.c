#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "parser.h"

int parseInput(char *input, Queue *q, int *count) {
    *count = 0;
    int errors = 0;
    char *token = strtok(input, " \n\t");
    while (token != NULL) {
        char *end;
        errno = 0;
        long value = strtol(token, &end, 10);
        if (*end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
            errors++;
        } else {
            if (!push_back(q, (int)value)) {
                return -1;
            }
            (*count)++;
        }
        token = strtok(NULL, " \n\t");
    }
    return errors;
}

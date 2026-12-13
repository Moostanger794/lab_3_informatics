#ifndef FILE_H
#define FILE_H
#include <stdio.h>
#include "queue.h"

void writeQueue(FILE *file, Queue *q);
int readFile(const char *filename);

#endif
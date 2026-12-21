#include "file.h"


int readFile(const char *filename){
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        printf("Не удалось открыть файл: %s\n", filename);
        return 1;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL){
        printf("%s", buffer);
    }
    fclose(file);
    return 0;
}
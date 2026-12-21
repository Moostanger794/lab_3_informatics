#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(time(NULL));
    for (int i = 1; i <= 1200; i++) {
        char filename[20];
        sprintf(filename, "test_%d.txt", i);
        FILE *file = fopen(filename, "w");
        if (file == NULL) {
            return 1;
        }
        for (int j = 0; j < i; j++) {
            int num = rand() % 20001 - 10000;
            fprintf(file, "%d ", num);
        }
        fprintf(file, "\n");

        fclose(file);
    }
    return 0;
}

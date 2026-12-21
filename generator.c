#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    for (int i = 1000; i <= 10000; i += 1000) {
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

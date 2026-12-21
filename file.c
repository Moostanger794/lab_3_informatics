#include "file.h"

FILE *openFile(char *filename) {
    return fopen(filename, "r");
}

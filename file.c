#include <stdio.h>
#include "file.h"

FILE* openFile(const char* path, const char* mode) {
    FILE *fp = fopen(path, mode);

    if (!fp) {
        printf("[Error] Unable to open file: %s\n", path);
    }

    return fp;
}
#include "utils.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

char* read_entire_file(const char* file_path) {
    FILE *file = fopen(file_path, "rb");

    if (file == NULL) return NULL;

    if (fseek(file, 0, SEEK_END) < 0) {
        fclose(file);
        return NULL;
    }

    long size = ftell(file);

    if (size < 0) {
        fclose(file);
        return NULL;
    }

    rewind(file);

    char *data = malloc(size + 1);

    if (data == NULL) {
        fclose(file);
        return NULL;
    }

    size_t read_size = fread(data, 1, size, file);
    assert(read_size == (size_t) size);

    data[size] = '\0';
    fclose(file);

    return data;
}

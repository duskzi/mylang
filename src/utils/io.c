#include <stdio.h>
#include <stdlib.h>

#include "error.h"
#include "io.h"

char *readfiletostr(const char *filepath) {

    FILE *source = fopen(filepath, "rb");
    if (source == NULL) {
        abort_errno("Failed to open '%s'", filepath);
    }

    /* Get file size */
    fseek(source, 0, SEEK_END);
    long length = ftell(source);
    fseek(source, 0, SEEK_SET);
    if (length < 0) {
        fclose(source);
        abort_errno("Failed to determine size of '%s'", filepath);
    }

    /* Allocate memory for file content and null terminator */
    char *file = malloc((size_t)length + 1);
    if (file == NULL) {
        fclose(source);
        abort_errno("Failed allocating memory for '%s'", filepath);
    }

    /* Read file content */
    size_t bytes_read = fread(file, sizeof(char), (size_t)length, source);
    fclose(source);
    if (bytes_read != (size_t)length) {
        free(file);
        abort_msg("Failed to read all of '%s' (read %zu of %ld bytes)",
                  filepath, bytes_read, length);
    }

    /* null terminator */
    file[length] = '\0';

    return file;
}

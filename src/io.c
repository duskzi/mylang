#include <stdio.h>
#include <stdlib.h>

/**
 * Opens 'file' and returns it as an allocated
 * C string. Must be freed later.
 */
char *readFileToStr(char *filepath){

    FILE *source = fopen(filepath, "rb");
    if (source == NULL) {
        perror("Failed to open file");
        exit(1);
    }
    
    /* Get file size */
    fseek(source, 0, SEEK_END);
    long length = ftell(source);
    fseek(source, 0, SEEK_SET);
    if (length < 0) {
        fclose(source);
        perror("Failed to determine file size");
        exit(1);
    }
    
    /* Allocate memory for file content and null terminator */
    char *file = malloc((size_t)length + 1);
    if (file == NULL) {
        fclose(source);
        perror("Failed allocating memory");
        exit(1);
    }
    
    /* Read file content */ 
    size_t bytes_read = fread(file, sizeof(char), (size_t)length, source);
    fclose(source);
    if (bytes_read != (size_t)length) {
        free(file);
        printf("Failed to read entire file (read %zu of %ld bytes)\n", bytes_read, length);
        exit(1);
    }

    /* null terminator */
    file[length] = '\0';
    
    return file;
}

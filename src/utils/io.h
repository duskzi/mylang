#ifndef MYLANG_IO_H
#define MYLANG_IO_H

/**
 * Opens 'file' and returns it as an allocated
 * C string. Must be freed later. Aborts on failure.
 */
char *readfiletostr(const char *filepath);

#endif /* MYLANG_IO_H */

#ifndef MYLANG_IO_H
#define MYLANG_IO_H

/**
 * Opens 'file' and returns it as an allocated
 * C string. Must be freed later.
 */ 
char *readfiletostr(char *filepath);
    
/**
 * Prints 'errmsg' and exit
 */
void error(const char *errmsg);

#endif /* MYLANG_IO_H */
#include <stdio.h>

#include "sstr.h"

void sstr(str_t *substr, char *start, int lenght) {
    substr->start = start;
    substr->len = lenght;
}

int sstrlen(str_t *substr) {
    return substr->len; 
}

void sstrputs(str_t *substr) {
    printf("%.*s", substr->len, substr->start);
    putchar('\n');
}
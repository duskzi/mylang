#include <stdio.h>
#include <string.h>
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

int sstreq(str_t *s1, const char *s2) {
    return memcmp(s1->start, s2, s1->len) == 0 && s2[s1->len] == '\0';
}
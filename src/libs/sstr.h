#ifndef MYLANG_SSTR_H
#define MYLANG_SSTR_H

typedef struct str str_t;

struct str {
    char *start;
    int len;
};

void sstr(str_t *substr, char *start, int lenght);
int sstrlen(str_t *substr);
void sstrputs(str_t *substr);

#endif /* MYLANG_SSTR_H */ 
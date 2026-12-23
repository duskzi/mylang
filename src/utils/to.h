#ifndef MYLANG_TO_H
#define MYLANG_TO_H

#include "../compiler/token.h"
#include "../compiler/types.h"

/* Return operator as string, e.g.: TOK_PLUS to "+" */
char *optostr(int op);
/* Return TOK_<keyword> or -1 in errors */
tokval strtotoken(char *str, int len);
/* Return TOK_<symbol> or -1 in errors */
tokval chartotoken(char ch);

#endif /* MYLANG_TO_H */
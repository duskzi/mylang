#ifndef MYLANG_LEXER_H
#define MYLANG_LEXER_H

#include "token.h"

typedef struct lexer lexer_t;

struct lexer {
    const char *path;
    char *source;
    token_t *tkns;
    int pos;
};

void lexer_init(lexer_t *lx, const char *path);
void lexer_pass(lexer_t *lx);
void lexer_free(lexer_t *lx);
void lexer_advance(lexer_t *lx);
token_t *tokenize(const char *path, char *source);

token_t *lexer_peek(lexer_t *lx);
token_t *lexer_peek_offset(lexer_t *lx, int offset);
token_t *lexer_previous(lexer_t *lx);

int lexer_check(lexer_t *lx, int ttype);
int lexer_match(lexer_t *lx, int argc, ...);
void lexer_consume(lexer_t *lx, int ttype, const char *msg);
void lexer_error(lexer_t *lx, token_t *tkn, const char *msg);

#endif /* MYLANG_LEXER_H */

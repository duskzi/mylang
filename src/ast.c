#include "token.h"

typedef struct node node_t;

typedef enum {
    N_NUMBER,
    N_IDENT,
    N_BINOP,
    N_UNARY,
    N_VARDECL,
    N_FUNDECL,
    N_PROGRAM
} nodekind_e;

struct node {
    nodekind_e kind;
    token_t *tok;

    union {
        struct { long value; }                      number;
        struct { const char *name; int len; }       ident;
        struct { int op; node_t *left, *right; }    binop;
        struct { int op; node_t *operand; }         unary;
        struct { node_t *ident; node_t *value; }    vardecl;
        struct {
            node_t *ident;
            node_t **params;
            node_t **body;
        } fundecl;
        struct { node_t **body; }                   program;
    };
};
/*
node_t *parse(token_t *tkns, arena_t *arena) {

    if(check(tkns, TKN_IDENTIFIER)) {
    }
}*/
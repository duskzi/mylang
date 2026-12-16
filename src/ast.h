#ifndef MYLANG_AST_H
#define MYLANG_AST_H

#include "token.h"
#include "libs/arena.h"
#include "libs/sstr.h"

typedef struct node node_t;
typedef struct parser parser_t;
typedef enum {
    N_NUMBER,
    N_STRING,
    N_IDENT,
    N_PROGRAM,
    N_BINOP,
    N_UNARY,
    N_VARDECL,
    N_FUNDECL
} 
node_e;

struct parser { 
    token_t *tkns; 
    arena_t *arena; 
};

struct node {
    union {
        long number;
        str_t string;
        str_t ident;
        node_t *program;
        struct { int op; node_t *left, *right; }        binop;
        struct { int op; node_t *operand; }             unary;
        struct { node_t *name, *value; }                vardecl;
        struct { str_t name; node_t *params, *body; }   fundecl;
    };
    node_e kind;
    int line;
};

void parser_init(parser_t *parser, token_t *tkns, arena_t *arena);
void node_print(node_t *node);
node_t *node_alloc(parser_t *parser, node_e kind, int line);
node_t *expression(parser_t *p);
node_t *equality(parser_t *p);
node_t *comparison(parser_t *p);
node_t *term(parser_t *p);
node_t *factor(parser_t *p);
node_t *unary(parser_t *p);
node_t *primary(parser_t *p);

#endif /* MYLANG_AST_H */
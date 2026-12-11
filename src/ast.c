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
    node_e kind;

    union {
        long number;
        str_t ident;
        str_t string;
        node_t *program;
        struct { int op; node_t *left, *right; }        binop;
        struct { int op; node_t *operand; }             unary;
        struct { node_t *name, *value; }                vardecl;
        struct { str_t name; node_t *params, *body; }   fundecl;
    };
};

void parser_init(parser_t *parser, token_t *tkns, arena_t arena) {
    parser->tkns = tkns;
    parser->arena = arena;
}

node_t *node_alloc(parser_t *parser, node_e kind, int line) {
    node_t *n = arena_alloc(parser->arena, sizeof(node_t));
    n->kind = kind; 
    n->line = line;
    return n;
}

node_t *equality(parser_t *p) {
    node_t *expr = comparison(p);

    while (match(p->tkns, 2, TKN_EQUAL, TKN_DEQUAL)) {
        token_t *operator = previous(p->tkns);
        node_t *right = comparison(p->tkns);

        node_t *bin = node_alloc(p->tkns, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }

    return expr;
}

node_t *comparison(parser_t *p) {
    node_t *expr = term(p);

    while (match(TKN_GREATER, TKN_GREATEREQUAL, TKN_LESS, TKN_LESSEQUAL)) {
        token_t *operator = previous(p->tkns);
        node_t *right = term(p);

        node_t *bin = node_alloc(p->tkns, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }
    return expr;
}

node_t *term(parser_t *p) {
    node_t *expr = factor(p);

    while (match(p->tkns, 2, TKN_MINUS, TKN_PLUS)) {
        token_t *operator = previous(p->tkns);
        node_t *right = factor(p);

        node_t *bin = node_alloc(p->tkns, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }
    return expr;
}

node_t *factor(parser_t *p) {
    node_t *expr = unary(p);

    while (match(p->tkns, 2, TKN_SLASH, TKN_STAR)) {
        token_t *operator = previous(p->tkns);
        node_t *right = unary(p);

        node_t *bin = node_alloc(p->tkns, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }
    return expr;
}

node_t *unary(parser_t *p) {
    while (match(p->tkns, 2, TKN_BANG, TKN_MINUS)) {
        token_t *operator = previous(p->tkns);
        node_t *right = unary(p);

        node_t *unary = node_alloc(p->tkns, N_UNARY, operator->line);
        unary->unary.operator = operator->ttype;
        unary->unary.right = right;
        return unary;
    }

    return primary(p);
}

node_t *primary(parser_t *p) {
    if (match(p->tkns, 1, TKN_NUMBER)) {
        token_t *t = previous(p->tkns);
        node_t *n = node_alloc(p, N_NUMBER, t->line);
        n->number = strtol(t->substr, NULL, 10);   /* stops at the first non-digit */
        return n;
    }

    if (match(p->tkns, 1, TKN_IDENTIFIER)) {
        token_t *t = previous(p->tkns);
        node_t *n = node_alloc(p, N_IDENT, t->line);
        n->ident = /* build a str_t from t->substr, t->sublen with whatever sstr.h gives you */;
        return n;
    }

    if (match(p->tkns, 1, TKN_LEFTPAR)) {
        node_t *expr = expression(p);
        consume(p, TKN_RIGHTPAR, "Expect ')' after expression.");
        return expr;            /* no Grouping node: the tree shape already encodes precedence */
    }

    parse_error(p, peek(p->tkns), "Expect expression.");
    return NULL;
}
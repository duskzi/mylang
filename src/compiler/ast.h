#ifndef MYLANG_AST_H
#define MYLANG_AST_H

#include "token.h" /* str_t, tokval */
#include "types.h" /* type_e */
#include "xmacro.h"

typedef struct node node_t;
typedef struct nodelist nodelist_t;
typedef struct parser parser_t;

/* X(name, kind, fields) */
#define NODETABLE(X)                                                                            \
    X(binop,        N_BINOP,        (tokval op; node_t *left, *right;))                         \
    X(unary,        N_UNARY,        (tokval op; node_t *operand;))                              \
    X(vardecl,      N_VARDECL,      (str_t type; node_t *name; node_t *value;))                 \
    X(assign,       N_ASSIGN,       (node_t *target; node_t *value;))                           \
    X(block,        N_BLOCK,        (node_t *decls;))                                           \
    X(print,        N_PRINT,        (node_t *expr;))                                            \
    X(ifstmt,       N_IFSTMT,       (node_t *expr; node_t *block; node_t *iforblock;))          \
    X(whilestmt,    N_WHILE,        (node_t *expr; node_t *block;))                             \
    X(funcstmt,     N_FUNC,         (str_t name; str_t type; node_t *params; ))                 \
    X(param,        N_PARAM,        (str_t var; str_t type;))
/*
function  -> "fn" IDENT params IDENT (block | ";")
params    -> "(" (param ("," param)*)? ")"
param     -> IDENT IDENT
*/

typedef enum {
    N_NUMBER,
    N_STRING,
    N_IDENT,
    N_PROGRAM,

    #define AST_ENUM(member, kind, fields) kind,
        NODETABLE(AST_ENUM)
    #undef AST_ENUM
} node_e;

struct node {
    union {
        long    number;
        str_t   string;
        str_t   ident;
        node_t *program;

        #define AST_UNION(member, kind, fields) struct { UNWRAP fields } member;
                NODETABLE(AST_UNION)
        #undef AST_UNION
    };
    node_t *next; /* Linked-list for nodes like 'block' */
    node_e  kind;
    type_e  type;
    int     line;
};

/* Linked-list helper */
struct nodelist {
    node_t *head;
    node_t *tail;
};

static inline void nodelist_push(nodelist_t *l, node_t *n) {
    if (l->tail) l->tail->next = n;
    else         l->head = n;
    l->tail = n;
}

node_t *node_alloc(parser_t *parser, node_e kind, int line);
void    node_print(node_t *n);

#endif /* MYLANG_AST_H */
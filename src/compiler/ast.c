#include <stdio.h> /* has NULL */
#include <string.h>

#include "../utils/to.h"

#include "ast.h"
#include "parser.h"

static void print_node(node_t *n) {
    if (!n) { printf("(null)"); return; }

    switch (n->kind) {
    case N_NUMBER:
        printf("%ld", n->number);
        break;
    case N_STRING:
        printf("%.*s", n->string.len, n->string.start);
        break;
    case N_IDENT:
        printf("%.*s", n->ident.len, n->ident.start);
        break;
    case N_BINOP:
        printf("(%s ", optostr(n->binop.op));
        print_node(n->binop.left);
        putchar(' ');
        print_node(n->binop.right);
        putchar(')');
        break;
    case N_UNARY:
        printf("(%s ", optostr(n->unary.op));
        print_node(n->unary.operand);
        putchar(')');
        break;
    case N_VARDECL:
        printf("(decl %.*s ", n->vardecl.type.len, n->vardecl.type.start);
        print_node(n->vardecl.name);
        putchar(' ');
        print_node(n->vardecl.value);
        putchar(')');
        break;
    case N_PROGRAM:
        printf("(program");
        for (node_t *d = n->program; d != NULL; d = d->next) {
            putchar(' ');
            print_node(d);
        }
        putchar(')');
        break;
    }
}

void node_print(node_t *n) {
    print_node(n);
    putchar('\n');
}

node_t *node_alloc(parser_t *parser, node_e kind, int line) {
    node_t *n = arena_alloc(parser->arena, sizeof(node_t));
    memset(n, 0, sizeof(node_t));
    n->kind = kind;
    n->line = line;
    return n;
}

void push(nodelist_t *l, node_t *n) {
    if (l->tail) l->tail->next = n;
    else l->head = n;
    l->tail = n;
};
#include <stdlib.h>
#include <stdio.h>
#include "ast.h"
#include "io.h"

void parser_init(parser_t *parser, token_t *tkns, arena_t *arena) {
    parser->tkns = tkns;
    parser->arena = arena;
}

node_t *node_alloc(parser_t *parser, node_e kind, int line) {
    node_t *n = arena_alloc(parser->arena, sizeof(node_t));
    n->kind = kind; 
    n->line = line;
    return n;
}

node_t *expression(parser_t *p) {
    return equality(p);
}

node_t *equality(parser_t *p) {
    printf("equality\n");
    node_t *expr = comparison(p);

    while (match(p->tkns, 2, TKN_DEQUAL, TKN_NOTEQUAL)) {
        token_t *operator = previous(p->tkns);
        node_t *right = comparison(p);

        node_t *bin = node_alloc(p, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }

    return expr;
}

node_t *comparison(parser_t *p) {
    printf("cmp\n");
    node_t *expr = term(p);

    while (match(p->tkns, 4, TKN_GREAT, TKN_GREATEQUAL, TKN_LESS, TKN_LESSEQUAL)) {
        token_t *operator = previous(p->tkns);
        node_t *right = term(p);

        node_t *bin = node_alloc(p, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }
    return expr;
}

node_t *term(parser_t *p) {
    printf("term\n");
    node_t *expr = factor(p);

    while (match(p->tkns, 2, TKN_MINUS, TKN_PLUS)) {
        token_t *operator = previous(p->tkns);
        node_t *right = factor(p);

        node_t *bin = node_alloc(p, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }
    return expr;
}

node_t *factor(parser_t *p) {
    printf("factor\n");
    node_t *expr = unary(p);

    while (match(p->tkns, 2, TKN_SLASH, TKN_STAR)) {
        token_t *operator = previous(p->tkns);
        node_t *right = unary(p);

        node_t *bin = node_alloc(p, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = expr;
        bin->binop.right = right;
        expr = bin;
    }
    return expr;
}

node_t *unary(parser_t *p) {
    printf("unary\n");
    if(match(p->tkns, 2, TKN_BANG, TKN_MINUS)) {
        token_t *operator = previous(p->tkns);
        node_t *right = unary(p);

        node_t *unary = node_alloc(p, N_UNARY, operator->line);
        unary->unary.op = operator->ttype;
        unary->unary.operand = right;
        return unary;
    }

    return primary(p);
}

node_t *primary(parser_t *p) {
    if (match(p->tkns, 1, TKN_NUMBER)) {
        token_t *t = previous(p->tkns);
        node_t *n = node_alloc(p, N_NUMBER, t->line);
        n->number = strtol(t->value.start, NULL, 10);   /* stops at the first non-digit */
        return n;
    }

    if (match(p->tkns, 1, TKN_IDENTIFIER)) {
        token_t *t = previous(p->tkns);
        node_t *n = node_alloc(p, N_IDENT, t->line);
        n->ident = t->value;
        return n;
    }

    if (match(p->tkns, 1, TKN_LEFTPAR)) {
        node_t *expr = expression(p);
        consume(p->tkns, TKN_RIGHTPAR, "Expect ')' after expression.");
        return expr;
    }

    error("Expect expression.");
    return NULL;
}

void node_print(node_t *node) {
    switch(node->kind) {
        case N_NUMBER:
            printf("%ld\n", node->number);
            break;
        case N_STRING:
            sstrputs(&node->string);
            break;    
        case N_IDENT:
            sstrputs(&node->ident);
            break;
        case N_BINOP:
            node_print(node->binop.left);
            printf("%c\n", node->binop.op);
            node_print(node->binop.right);
            break;
        case N_UNARY:
            node_print(node->unary.operand);
            printf("%c\n", node->unary.op);
    }
}
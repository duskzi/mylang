#ifndef MYLANG_PARSER_H
#define MYLANG_PARSER_H

#include "../utils/arena.h"
#include "lexer.h"
#include "ast.h"

typedef struct parser parser_t;

struct parser {
    lexer_t *lex;
    arena_t *arena;
};

void parser_init(parser_t *p, lexer_t *lex, arena_t *arena);
node_t *program(parser_t *p);
node_t *declaration(parser_t *p);
node_t *vardecl(parser_t *p);
node_t *statement(parser_t *p);
node_t *parseprint(parser_t *p);
node_t *parseblock(parser_t *p);
node_t *parseif(parser_t *p);
node_t *parsewhile(parser_t *p);
node_t *expression(parser_t *p);
node_t *unary(parser_t *p);
node_t *primary(parser_t *p);
static node_t *simple_stmt(parser_t *p);

#endif /* MYLANG_PARSER_H */
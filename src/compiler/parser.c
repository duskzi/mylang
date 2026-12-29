#include <errno.h>
#include <stdlib.h>

#include "parser.h"
#include "ast.h"

void parser_init(parser_t *parser, lexer_t *lex, arena_t *arena) {
    parser->lex = lex;
    parser->arena = arena;
}

/* program   -> decl* EOF */
node_t *program(parser_t *p) {
    lexer_t *lx = p->lex;
    node_t *prog = node_alloc(p, N_PROGRAM, lexer_peek(lx)->line);

    nodelist_t decls = {0};
    while (!lexer_check(lx, TOK_EOF))
        nodelist_push(&decls, declaration(p));

    prog->program = decls.head;
    return prog;
}

/* decl      -> vardecl ";" | stmt */
node_t *declaration(parser_t *p) {
    lexer_t *lx = p->lex;

    /* IDENT IDENT can only be a variable declaration */
    if (lexer_check(lx, TOK_IDENTIFIER)) {
        if (lexer_peek_offset(lx, 1)->ttype == TOK_IDENTIFIER) {
            node_t *d = vardecl(p);
            lexer_consume(lx, TOK_SEMICOLON, "Expect ';' after the variable declaration.");
            return d;
        }
    }

    if(lexer_check(lx, TOK_FUNC)) {
        node_t *f = funcdecl(p);
        lexer_consume(lx, TOK_SEMICOLON, "Expect ';' after the function declaration.");
        return f;
    }

    return statement(p);
}

/* vardecl   -> IDENT IDENT ( "=" expr )? */
node_t *vardecl(parser_t *p) {
    lexer_t *lx = p->lex;

    lexer_consume(lx, TOK_IDENTIFIER, "Expect a type name.");
    token_t *type = lexer_previous(lx);

    lexer_consume(lx, TOK_IDENTIFIER, "Expect a variable name after the type.");
    token_t *name = lexer_previous(lx);

    node_t *value = NULL;
    if (lexer_match(lx, 1, TOK_EQUAL))
        value = expression(p);

    node_t *ident = node_alloc(p, N_IDENT, name->line);
    ident->ident = name->value;

    node_t *decl = node_alloc(p, N_VARDECL, type->line);
    decl->vardecl.type = type->value;
    decl->vardecl.name = ident;
    decl->vardecl.value = value;
    return decl;
}

/* function  -> "fn" IDENT "(" params ")" IDENT (block | ";") */
node_t *funcdecl(parser_t *p) {
    lexer_t *lx = p->lex;

    /* TODO: see if I need to check unreacheable Expects */
    lexer_consume(lx, TOK_FUNC, "Expect 'fn'.");
    lexer_consume(lx, TOK_IDENTIFIER, "Expect a function name.");
    token_t *name = lexer_previous(lx);

    lexer_consume(lx, '(', "Expect '(' after function name.");
    node_t *params = parse_params(p);
    lexer_consume(lx, '(', "Expect ')' after function parameters.");
    
    str_t type = lexer_peek(lx)->value;
    lexer_advance(lx);

    node_t *block = parseblock(p);

    node_t *ident = node_alloc(p, N_IDENT, name->line);
    ident->ident = name->value;

    node_t *fdecl = node_alloc(p, N_FUNC, name->line);
    fdecl->funcdecl.name = ident->ident;
    fdecl->funcdecl.params = params;
    fdecl->funcdecl.type = type;
    return funcdecl;
}

/*
   param     -> IDENT IDENT
   params    -> (param ("," param)*)? 
*/
static node_t *parse_param(parser_t *p) {
    lexer_t *lx = p->lex;

    lexer_consume(lx, TOK_IDENTIFIER, "expected parameter name");
    node_t *n = node_alloc(p, N_PARAM, lexer_previous(lx)->line);
    n->param.var = lexer_previous(lx)->value;

    lexer_consume(lx, TOK_IDENTIFIER, "expected parameter type");
    n->param.type = lexer_previous(lx)->value;

    return n;
}

node_t *parse_params(parser_t *p) {
    lexer_t *lx = p->lex;
    nodelist_t list = {0};

    /* Empty list case */
    if (lexer_peek(lx)->ttype == TOK_RIGHTPAR) 
        return NULL;

    nodelist_push(&list, param(p));

    while (lexer_peek(lx)->ttype == TOK_COMMA) {
        lexer_advance(lx);
        nodelist_push(&list, parse_param(p));
    }

    return list.head;
}

/* stmt      -> ifstmt | whilestmt | block | simple */
node_t *statement(parser_t *p) {
    lexer_t *lx = p->lex;

    if (lexer_check(lx, TOK_PRINT))     return parseprint(p);
    if (lexer_check(lx, TOK_IF))        return parseif(p);
    if (lexer_check(lx, TOK_WHILE))     return parsewhile(p);
    if (lexer_check(lx, TOK_LEFTBRACE)) return parseblock(p);
    return simple_stmt(p);
}

/* simple    -> expr ( "=" expr )? ";" */
static node_t *simple_stmt(parser_t *p) {
    lexer_t *lx = p->lex;
    node_t *target = expression(p);

    if (lexer_match(lx, 1, TOK_EQUAL)) {
        int line = lexer_previous(lx)->line;
        node_t *value = expression(p);
        lexer_consume(lx, TOK_SEMICOLON, "Expect ';' after assignment.");

        node_t *a = node_alloc(p, N_ASSIGN, line);
        a->assign.target = target;
        a->assign.value = value;
        return a;
    }

    lexer_consume(lx, TOK_SEMICOLON, "Expect ';' after expression.");
    return target;   /* plain expression statement */
}

/* block     -> "print" primary ";" */
node_t *parseprint(parser_t *p) {
    lexer_t *lx = p->lex;
    int line = lexer_peek(lx)->line;

    lexer_consume(lx, TOK_PRINT, "Expect 'print'.");

    node_t *expr = expression(p);
    lexer_consume(lx, TOK_SEMICOLON, "Expect ';' after expression.");

    node_t *print = node_alloc(p, N_PRINT, line);
    print->print.expr = expr;
    return print;
}

/* block     -> "{" decl* "}" */
node_t *parseblock(parser_t *p) {
    lexer_t *lx = p->lex;
    int line = lexer_peek(lx)->line;

    lexer_consume(lx, TOK_LEFTBRACE, "Expect '{' before block.");

    nodelist_t body = {0};
    while (!lexer_check(lx, TOK_RIGHTBRACE) && !lexer_check(lx, TOK_EOF))
        nodelist_push(&body, declaration(p));

    lexer_consume(lx, TOK_RIGHTBRACE, "Expect '}' after block.");

    node_t *block = node_alloc(p, N_BLOCK, line);
    block->block.decls = body.head;
    return block;
}

/* ifstmt    -> "if" expr block ( "else" ( ifstmt | block ) )? */
node_t *parseif(parser_t *p) {
    lexer_t *lx = p->lex;
    int line = lexer_peek(lx)->line;

    lexer_consume(lx, TOK_IF, "Expect 'if'.");

    node_t *cond = expression(p);
    node_t *then = parseblock(p);
    node_t *iforblock = NULL;

    if (lexer_match(lx, 1, TOK_ELSE)) {
        if (lexer_check(lx, TOK_IF)) iforblock = parseif(p);
        else iforblock = parseblock(p);
    }

    node_t *n = node_alloc(p, N_IFSTMT, line);
    n->ifstmt.expr = cond;
    n->ifstmt.block = then;
    n->ifstmt.iforblock = iforblock;
    return n;
}

/* whilestmt -> "while" expr block */
node_t *parsewhile(parser_t *p) {
    lexer_t *lx = p->lex;
    int line = lexer_peek(lx)->line;

    lexer_consume(lx, TOK_WHILE, "Expect 'while'.");

    node_t *cond = expression(p);
    node_t *body = parseblock(p);

    node_t *n = node_alloc(p, N_WHILE, line);
    n->whilestmt.expr = cond;
    n->whilestmt.block = body;
    return n;
}

/*
 * binary precedence:
 *   4   *   /
 *   3   +   -
 *   2   <   <=  >  >=
 *   1   ==  !=
 */
static int binop_prec(int ttype) {
    switch (ttype) {
        case TOK_STAR:
        case TOK_SLASH:         return 4;
        case TOK_PLUS:
        case TOK_MINUS:         return 3;
        case TOK_LESS:
        case TOK_LESSEQUAL:
        case TOK_GREAT:
        case TOK_GREATEQUAL:    return 2;
        case TOK_DEQUAL:
        case TOK_NOTEQUAL:      return 1;
        default:                return 0;
    }
}

/* binary    -> unary ( OP unary )*   (precedence climbing) */
static node_t *parse_binary(parser_t *p, int min_prec) {
    node_t *left = unary(p);

    for (;;) {
        token_t *operator = lexer_peek(p->lex);
        int prec = binop_prec(operator->ttype);
        if (prec == 0 || prec < min_prec) break;

        lexer_advance(p->lex);
        node_t *right = parse_binary(p, prec + 1);

        node_t *bin = node_alloc(p, N_BINOP, operator->line);
        bin->binop.op = operator->ttype;
        bin->binop.left = left;
        bin->binop.right = right;
        left = bin;
    }

    return left;
}

/* expr      -> binary */
node_t *expression(parser_t *p) {
    return parse_binary(p, 1);
}

/* unary     -> ( "!" | "-" ) unary | primary */
node_t *unary(parser_t *p) {
    if (lexer_match(p->lex, 2, TOK_BANG, TOK_MINUS)) {
        token_t *operator = lexer_previous(p->lex);
        node_t *right = unary(p);

        node_t *node = node_alloc(p, N_UNARY, operator->line);
        node->unary.op = operator->ttype;
        node->unary.operand = right;
        return node;
    }

    return primary(p);
}

/* primary   -> NUMBER | STRING | IDENT | "(" expr ")" */
node_t *primary(parser_t *p) {
    if (lexer_match(p->lex, 1, TOK_NUMBER)) {
        token_t *t = lexer_previous(p->lex);
        node_t *n = node_alloc(p, N_NUMBER, t->line);
        /* strtol stops at the first non-digit, which the lexer guarantees follows the token */
        errno = 0;
        n->number = strtol(t->value.start, NULL, 10);
        if (errno == ERANGE) lexer_error(p->lex, t, "Number literal is too large.");
        return n;
    }

    if (lexer_match(p->lex, 1, TOK_STRING)) {
        token_t *t = lexer_previous(p->lex);
        node_t *n = node_alloc(p, N_STRING, t->line);
        n->string = t->value;
        return n;
    }

    if (lexer_match(p->lex, 1, TOK_IDENTIFIER)) {
        token_t *t = lexer_previous(p->lex);
        node_t *n = node_alloc(p, N_IDENT, t->line);
        n->ident = t->value;
        return n;
    }

    if (lexer_match(p->lex, 1, TOK_LEFTPAR)) {
        node_t *expr = expression(p);
        lexer_consume(p->lex, TOK_RIGHTPAR, "Expect ')' after expression.");
        return expr;
    }

    lexer_error(p->lex, lexer_peek(p->lex), "Expect expression.");
    return NULL;
}
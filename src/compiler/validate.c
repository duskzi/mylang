#include <string.h>

#include "../utils/error.h"
#include "../utils/sstr.h"
#include "validate.h"

#define MAX_SYMBOLS 256

typedef struct { str_t name; type_e type; } symbol_t;

/* Visible variables, used as a stack: leaving a block just lowers 'nsyms' */
static symbol_t syms[MAX_SYMBOLS];
static int nsyms;
static const char *path;

static void check_stmt(node_t *n);

static type_e strtotype(str_t *s) {
#define X(name, kind, cname) if (sstreq(s, name)) return kind;
    TYPETABLE(X)
#undef X
    return T_INVALID;
}

static symbol_t *lookup(str_t name) {
    for (int i = nsyms - 1; i >= 0; i--)
        if (syms[i].name.len == name.len &&
            memcmp(syms[i].name.start, name.start, name.len) == 0)
            return &syms[i];
    return NULL;
}

static int isnum(type_e t) { return t == T_INT || t == T_FLOAT; }
static int iscond(type_e t) { return t == T_INT || t == T_BOOL; }

/* Can a value of type 'from' be stored in a variable of type 'to'? */
static int assignable(type_e to, type_e from) {
    return to == from || (to == T_FLOAT && from == T_INT);
}

/* Every expression gets a type, saved in n->type and returned */
static type_e check_expr(node_t *n) {
    switch (n->kind) {
    case N_NUMBER: return n->type = T_INT;
    case N_STRING: return n->type = T_STRING;

    case N_IDENT: {
        symbol_t *s = lookup(n->ident);
        if (!s) abort_at(path, n->line, "undeclared variable '%.*s'.", n->ident.len, n->ident.start);
        return n->type = s->type;
    }

    case N_UNARY: {
        type_e t = check_expr(n->unary.operand);
        if (n->unary.op == TOK_BANG) {
            if (!iscond(t)) abort_at(path, n->line, "'!' needs a bool or int.");
            return n->type = T_BOOL;
        }
        if (!isnum(t)) abort_at(path, n->line, "'-' needs a number.");
        return n->type = t;
    }

    case N_BINOP: {
        type_e l = check_expr(n->binop.left);
        type_e r = check_expr(n->binop.right);
        int nums = isnum(l) && isnum(r);

        switch (n->binop.op) {
        case TOK_DEQUAL:
        case TOK_NOTEQUAL:
            if (!nums && !(l == T_BOOL && r == T_BOOL))
                abort_at(path, n->line, "these types can't be compared.");
            return n->type = T_BOOL;
        case TOK_LESS:
        case TOK_LESSEQUAL:
        case TOK_GREAT:
        case TOK_GREATEQUAL:
            if (!nums) abort_at(path, n->line, "comparison needs numbers.");
            return n->type = T_BOOL;
        default: /* + - * / */
            if (!nums) abort_at(path, n->line, "arithmetic needs numbers.");
            return n->type = (l == T_FLOAT || r == T_FLOAT) ? T_FLOAT : T_INT;
        }
    }

    default:
        abort_at(path, n->line, "expected an expression.");
    }
}

static void check_cond(node_t *n) {
    if (!iscond(check_expr(n))) abort_at(path, n->line, "condition must be a bool or int.");
}

static void check_list(node_t *n) {
    for (; n; n = n->next) check_stmt(n);
}

static void check_stmt(node_t *n) {
    switch (n->kind) {
    case N_PROGRAM:
        check_list(n->program);
        break;

    case N_VARDECL: {
        str_t type = n->vardecl.type;
        str_t name = n->vardecl.name->ident;

        n->type = strtotype(&type);
        if (n->type == T_INVALID)
            abort_at(path, n->line, "invalid type '%.*s'.", type.len, type.start);
        if (lookup(name))
            abort_at(path, n->line, "'%.*s' is already declared.", name.len, name.start);
        /* check the value before adding the name, so 'int x = x;' fails */
        if (n->vardecl.value && !assignable(n->type, check_expr(n->vardecl.value)))
            abort_at(path, n->line, "wrong type for '%.*s'.", name.len, name.start);
        if (nsyms == MAX_SYMBOLS)
            abort_at(path, n->line, "too many variables.");

        syms[nsyms++] = (symbol_t){ name, n->type };
        n->vardecl.name->type = n->type;
        break;
    }

    case N_ASSIGN:
        if (n->assign.target->kind != N_IDENT)
            abort_at(path, n->line, "can only assign to a variable.");
        if (!assignable(check_expr(n->assign.target), check_expr(n->assign.value)))
            abort_at(path, n->line, "wrong type in assignment.");
        break;

    case N_BLOCK: {
        int mark = nsyms;
        check_list(n->block.decls);
        nsyms = mark; /* forget the block's variables */
        break;
    }

    case N_PRINT:
        check_expr(n->print.expr);
        break;

    case N_IFSTMT:
        check_cond(n->ifstmt.expr);
        check_stmt(n->ifstmt.block);
        if (n->ifstmt.iforblock) check_stmt(n->ifstmt.iforblock);
        break;

    case N_WHILE:
        check_cond(n->whilestmt.expr);
        check_stmt(n->whilestmt.block);
        break;

    default: /* plain expression statement */
        check_expr(n);
        break;
    }
}

void validate(node_t *ast, const char *source_path) {
    path = source_path;
    nsyms = 0;
    check_stmt(ast);
}

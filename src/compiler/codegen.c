#include <stdio.h>
#include <stdarg.h>

#include "codegen.h"
#include "ast.h"
#include "../utils/error.h"
#include "../utils/to.h"

static void gen_expr(codegen_t *cg, node_t *n);
static void gen_stmt(codegen_t *cg, node_t *n);
static void gen_block(codegen_t *cg, node_t *n);
static void gen_if(codegen_t *cg, node_t *n);

void codegen_init(codegen_t *cg, FILE *out) {
    cg->out = out;
    cg->indent = 0;
}

static void emit(codegen_t *cg, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(cg->out, fmt, args);
    va_end(args);
}

static void emitind(codegen_t *cg) {
    for (int i = 0; i < cg->indent; i++) fputs(MYLANG_INDENTATION, cg->out);
}

static void gen_expr(codegen_t *cg, node_t *n) {
    if (!n) abort_msg("internal: codegen got a null expression");

    switch (n->kind) {
    case N_NUMBER:
        emit(cg, "%ld", n->number);
        break;
case N_STRING: {
    int len = n->string.len;            // includes the quotes
    const char *s = n->string.start;
    emit(cg, "(str_t){.start = ({ static char s_[sizeof(%.*s) - 1] = %.*s; s_; }), "
             ".len = sizeof(%.*s) - 1}",
         len, s, len, s, len, s);
    break;
}
    case N_IDENT:
        emit(cg, "%.*s", n->ident.len, n->ident.start);
        break;
    case N_BINOP:
        emit(cg, "(");
        gen_expr(cg, n->binop.left);
        emit(cg, " %s ", optostr(n->binop.op));
        gen_expr(cg, n->binop.right);
        emit(cg, ")");
        break;
    case N_UNARY:
        emit(cg, "(%s", optostr(n->unary.op));
        gen_expr(cg, n->unary.operand);
        emit(cg, ")");
        break;

    /* Statements can't appear inside an expression */
    case N_PROGRAM:
    case N_VARDECL:
    case N_ASSIGN:
    case N_BLOCK:
    case N_IFSTMT:
    case N_WHILE:
    case N_PRINT:
        abort_msg("internal: statement used as an expression");
        break;
    }
}

/* block -> "{" decl* "}" */
static void gen_block(codegen_t *cg, node_t *n) {
    emit(cg, "{\n");
    cg->indent++;
    for (node_t *s = n->block.decls; s != NULL; s = s->next)
        gen_stmt(cg, s);
    cg->indent--;
    emitind(cg);
    emit(cg, "}");
}

/* if (cond) { ... } else if (cond) { ... } else { ... } */
static void gen_if(codegen_t *cg, node_t *n) {
    emit(cg, "if (");
    gen_expr(cg, n->ifstmt.expr);
    emit(cg, ") ");
    gen_block(cg, n->ifstmt.block);

    if (n->ifstmt.iforblock) {
        emit(cg, " else ");
        if (n->ifstmt.iforblock->kind == N_IFSTMT) gen_if(cg, n->ifstmt.iforblock);
        else gen_block(cg, n->ifstmt.iforblock);
    }
}

static const char *ctype(type_e type) {
#define X(name, kind, cname) if (type == kind) return cname;
    TYPETABLE(X)
#undef X
    abort_msg("internal: node without a type");
}

static void gen_stmt(codegen_t *cg, node_t *n) {
    if (!n) abort_msg("internal: codegen got a null statement");

    switch (n->kind) {
    case N_VARDECL:
        emitind(cg);
        emit(cg, "%s ", ctype(n->type));
        gen_expr(cg, n->vardecl.name);
        if (n->vardecl.value) {
            emit(cg, " = ");
            gen_expr(cg, n->vardecl.value);
        }
        emit(cg, ";\n");
        break;
    case N_ASSIGN:
        emitind(cg);
        gen_expr(cg, n->assign.target);
        emit(cg, " = ");
        gen_expr(cg, n->assign.value);
        emit(cg, ";\n");
        break;
    case N_BLOCK:
        emitind(cg);
        gen_block(cg, n);
        emit(cg, "\n");
        break;
    case N_PRINT:
        emitind(cg);
        if (n->print.expr->type == T_STRING) {
            emit(cg, "print_str(");
        } else {
            emit(cg, "printf(\"%s\\n\", ",
                 n->print.expr->type == T_FLOAT ? "%g" : "%d");
        }
        gen_expr(cg, n->print.expr);
        emit(cg, ");\n");
        break;
    case N_IFSTMT:
        emitind(cg);
        gen_if(cg, n);
        emit(cg, "\n");
        break;
    case N_WHILE:
        emitind(cg);
        emit(cg, "while (");
        gen_expr(cg, n->whilestmt.expr);
        emit(cg, ") ");
        gen_block(cg, n->whilestmt.block);
        emit(cg, "\n");
        break;

    case N_NUMBER:
    case N_STRING:
    case N_IDENT:
    case N_BINOP:
    case N_UNARY:
        emitind(cg);
        gen_expr(cg, n);
        emit(cg, ";\n");
        break;

    case N_PROGRAM:
        abort_msg("internal: program node inside a statement list");
        break;
    }
}

void generate(codegen_t *cg, node_t *n) {
    if (!n || n->kind != N_PROGRAM)
        abort_msg("internal: codegen expects a program node");

    emit(cg, "#include <stdio.h>\n");
    emit(cg, "#include <stddef.h>\n");
    emit(cg, "typedef struct {char *start; size_t len; } str_t;\n");
    emit(cg, "static void print_str(str_t s) { fwrite(s.start, 1, s.len, stdout); putchar('\\n'); }\n");
    emit(cg, "int main(void) {\n");
    cg->indent++;
    for (node_t *d = n->program; d != NULL; d = d->next)
        gen_stmt(cg, d);
    emitind(cg);
    emit(cg, "return 0;\n");
    cg->indent--;
    emit(cg, "}\n");
}
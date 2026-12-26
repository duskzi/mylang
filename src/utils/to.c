#include <string.h>

#include "../compiler/token.h"
#include "../compiler/types.h"
#include "sstr.h"

char *optostr(int op) {
    switch (op) {
        case TOK_PLUS:        return "+";
        case TOK_MINUS:       return "-";
        case TOK_STAR:        return "*";
        case TOK_SLASH:       return "/";
        case TOK_BANG:        return "!";
        case TOK_DEQUAL:      return "==";
        case TOK_NOTEQUAL:    return "!=";
        case TOK_GREAT:       return ">";
        case TOK_GREATEQUAL:  return ">=";
        case TOK_LESS:        return "<";
        case TOK_LESSEQUAL:   return "<=";
        default:              return "?";
    }
}

static inline int strmatch(const char *str, const char *kw, size_t len) {
    return strncmp(str, kw, len) == 0 && kw[len] == '\0';
}

tokval strtotoken(char *str, int len) {
    if(strmatch(str, "print", len)) return TOK_PRINT;
    else if(strmatch(str, "if", len)) return TOK_IF;
    else if(strmatch(str, "else", len)) return TOK_ELSE;
    else if(strmatch(str, "for", len)) return TOK_FOR;
    else if(strmatch(str, "while", len)) return TOK_WHILE;
    else if(strmatch(str, "fn", len)) return TOK_FUNC;
    return -1;
}

/* All language characters */
static const char symbols[] = {
	'!', '"', '#', '$', '%', '&', '\'', '(', ')', '*', '+', ',', '-',
	'.', '/', ':', ';', '<', '=', '>', '?', '@', '[', ']', '{', '}'
};

tokval chartotoken(char ch) {
    char *isvalid = (char*) memchr(symbols, ch, sizeof(symbols));
    if(isvalid == NULL) return -1;
    return (int) *isvalid;
}


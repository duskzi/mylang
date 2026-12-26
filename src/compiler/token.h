#ifndef MYLANG_TOKEN_H
#define MYLANG_TOKEN_H

#include "../utils/sstr.h"

/**
 * Token types
 * Single character types matches its
 * ascii value, e.g: '.' = '46'. It
 * helps casting char to token and 
 * removes a possible huge switch 
 * statement.
 */
#define TOK_EOF 0
#define TOK_BANG 33
#define TOK_DOUBLEQUOTE 34
#define TOK_HASH 35
#define TOK_DOLLAR 36
#define TOK_PERCENT 37
#define TOK_AMPERSAND 38
#define TOK_SINGLEQUOTE 39
#define TOK_LEFTPAR 40
#define TOK_RIGHTPAR 41
#define TOK_STAR 42
#define TOK_PLUS 43
#define TOK_COMMA 44
#define TOK_MINUS 45
#define TOK_DOT 46
#define TOK_SLASH 47
#define TOK_COLON 58
#define TOK_SEMICOLON 59
#define TOK_LESS 60
#define TOK_EQUAL 61
#define TOK_GREAT 62
#define TOK_QUESTION 63
#define TOK_AT 64
#define TOK_LEFTBRACKET 91
#define TOK_RIGHTBRACKET 93
#define TOK_LEFTBRACE 123
#define TOK_RIGHTBRACE 125


#define TOK_FUNC 242
#define TOK_PRINT 243
#define TOK_IF 244
#define TOK_ELSE 245
#define TOK_FOR 246
#define TOK_WHILE 247
#define TOK_RETURN 248

#define TOK_DEQUAL 249        /* == */
#define TOK_NOTEQUAL 250      /* != */
#define TOK_GREATEQUAL 251    /* >= */
#define TOK_LESSEQUAL 252     /* <= */

#define TOK_IDENTIFIER 253
#define TOK_STRING 254
#define TOK_NUMBER 255

typedef struct token token_t;
typedef unsigned int tokval;

struct token {
    str_t value;
    int ttype, line;
};

#endif /* MYLANG_TOKEN_H */
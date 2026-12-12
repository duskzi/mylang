/*
    token.h

    Role: 
        token.h provide a set of functions to manipulate tokens
        such as 'tokenize', 'peek', 'check', etc...
    
    Provided data:
        | Struct        | Alias
        struct token    token_t        
*/

#ifndef MYLANG_TOKEN_H
#define MYLANG_TOKEN_H

#include "libs/sstr.h"

/**
 * Token types
 * Single character types matches its
 * ascii value, e.g: '.' = '46'. It
 * helps casting char to token and 
 * removes a possible huge switch 
 * statement.
 */
#define TKN_EOF 0
#define TKN_EXCLAMATION 33
#define TKN_DOUBLEQUOTE 34
#define TKN_HASH 35
#define TKN_DOLLAR 36
#define TKN_PERCENT 37
#define TKN_AMPERSAND 38
#define TKN_SINGLEQUOTE 39
#define TKN_LEFTPAR 40
#define TKN_RIGHTPAR 41
#define TKN_ASTERISK 42
#define TKN_PLUS 43
#define TKN_COMMA 44
#define TKN_MINUS 45
#define TKN_DOT 46
#define TKN_SLASH 47
#define TKN_COLON 58
#define TKN_SEMICOLON 59
#define TKN_LESS 60
#define TKN_EQUAL 61
#define TKN_GREAT 62
#define TKN_QUESTION 63
#define TKN_AT 64
#define TKN_LEFTBRACKET 91
#define TKN_RIGHTBRACKET 93
#define TKN_LEFTBRACE 123
#define TKN_RIGHTBRACE 125

#define TKN_DEQUAL 249        /* == */
#define TKN_NOTEQUAL 250      /* != */
#define TKN_GREATEQUAL 251    /* >= */
#define TKN_LESSEQUAL 252     /* <= */

#define TKN_IDENTIFIER 253
#define TKN_STRING 254
#define TKN_NUMBER 255

typedef struct token token_t;

struct token {
    str_t value;
    int ttype, line;
};

token_t *tokenize(char *file);
void advance(token_t *tkns);
token_t *peek_offset(token_t *tkns, int offset);
token_t *peek(token_t *tkns);
token_t *previous(token_t *tkns);
int check(token_t *tkns, int ttype);
int match(token_t *tkns, int argc, ...);
int getidx(token_t *tkns);
void consume(token_t *tkns, int ttype, const char *errmsg);
void parse_error(token_t *tkn, const char *errmsg);

#endif /* MYLANG_TOKEN_H */
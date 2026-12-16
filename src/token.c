#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#include "libs/stb_ds.h"
#include "token.h"

/* All language characters */
const char symbols[] = {
	'!', '"', '#', '$', '%', '&', '\'', '(', ')', '*', '+', ',', '-',
	'.', '/', ':', ';', '<', '=', '>', '?', '@', '[', ']', '{', '}'
};

static int token_pos = 0;

/** 
 * DO NOT use these macros outside 'tokenize'
 */
#define push(ttype, len, start) \
    arrput(tkns, ((token_t) { (str_t){ start, len }, ttype, line }))

#define match2(char1, char2) \
    (*i == char1 && *(i+1) == char2)

token_t *tokenize(char *source) {

    token_t *tkns = NULL;
	char *i = source;
	int line = 1;

	while (*i != '\0') {
		/* Non-ascii chars */
		if (!isascii(*i)) {
			printf("Character %c at line %d not supported.\n", *i, line);
			arrfree(tkns);
            free(source);
			exit(1);
		}

		if (isalpha(*i) || *i == '_') {
			char *start = i;
			int len = 0;
			while (isalnum(*i) || *i == '_') {
				len++;
				i++;
			}
            push(TKN_IDENTIFIER, len, start);
            i--; 
		}
		else if (*i == '"') {
			char *start = i;
			int len = 1;
			i++;
			while (*i != '\0' && *i != '"') {
			    /* Multiline strings TODO: check if lang support """ thing */
				if (*i == '\n') line++; 
				len++;
				i++;
			}
			if (*i == '"') len++;
			else {
				printf("Unterminated string literal at line %d\n", line);
                arrfree(tkns);
                free(source);
                exit(1);
			}
            push(TKN_STRING, len, start);
		}
		else if (isdigit(*i)) {
			char *start = i;
			int len = 0;
			while (isdigit(*i)) {
				len++;
				i++;
			}
            push(TKN_NUMBER, len, start);
			i--;
		}
		else if (match2('=', '=')) {
            push(TKN_DEQUAL, 2, i), i++;
        }
        else if (match2('!', '=')) {
            push(TKN_NOTEQUAL, 2, i), i++;
        }
        else if (match2('<', '=')) {
            push(TKN_GREATEQUAL, 2, i), i++;
        }
        else if (match2('>', '=')) {
            push(TKN_LESSEQUAL, 2, i), i++;
        }
        else {
            
            /**
             * If '*i' is a known symbol, we can directly insert it in 'tkns'
             * because the token type matches the char ascii value.
             * TODO: although '*i' is ascii, check if int cast can go wrong.
             */
			char *is_valid_symbol = (char*) memchr(symbols, *i, sizeof(symbols));
			if (is_valid_symbol != NULL) {
                push((int) *i, 1, i);
			} else {
				switch (*i) {
                    /* Comments */
                    case '|': 
                        while (*i != '\n' && *i != '\0') {
                            i++;
                        }
                        i--;
                        break;
                    /* Skip lines, tabs, etc*/
                    case '\n':
                        line++;
                        break;
                    case ' ':
                    case '\t':
                    case '\r': 
                        break;
                    default:
                        printf("Unexpected character '%c' at line %d\n", *i, line);
                        break;
				}
			}
		}
		i++;
	}

	/* End of tokens */
	push(TKN_EOF, 0, NULL);

	/* 'tkns' must be freed later */
	return tkns;
}

#undef push
#undef match2

static inline void assert_bounds(token_t *tkns, int access_pos, const char *msg) {
	if(arrlen(tkns) <= access_pos || access_pos < 0) {
		puts(msg);
		exit(1);
	}
}

void advance(token_t *tkns) {
	assert_bounds(tkns, token_pos + 1, "Advance 'pos' reached out of bounds");
    token_pos++;
}

token_t *peek_offset(token_t *tkns, int offset) {
	assert_bounds(tkns, token_pos + offset, "Peek offset accessed out of bounds");
	return &tkns[token_pos + offset];
}

token_t *peek(token_t *tkns) {
	assert_bounds(tkns, token_pos, "Peek accessed out of bounds");
	return &tkns[token_pos];
}

token_t *previous(token_t *tkns) {
	assert_bounds(tkns, token_pos-1, "Advance 'pos' reached out of bounds");
	return &tkns[token_pos-1];
}

int check(token_t *tkns, int ttype) {
	return peek(tkns)->ttype == ttype;
}

int match(token_t *tkns, int argc, ...) {
	va_list args;
	va_start(args, argc);

	for (int i = 0; i < argc; i++) {
        if(check(tkns, va_arg(args, int))) {
			advance(tkns);
			va_end(args);
			return 1;
		}
	}

	va_end(args);
	return -1;
}

int getidx(token_t *tkns) {
	return token_pos;
}

void parse_error(token_t *tkn, const char *msg) {
    if (tkn->ttype == TKN_EOF) {
        fprintf(stderr, "line %d: error at end of file: %s\n", tkn->line, msg);
	}
	else {
        fprintf(stderr, "line %d: error at '%.*s': %s\n", tkn->line, tkn->value.len, tkn->value.start, msg);
	}
    exit(1);
}

void consume(token_t *tkns, int ttype, const char *msg) {
    if (check(tkns, ttype)) {
        advance(tkns);
        return;
    }
    parse_error(peek(tkns), msg);
}
#include <ctype.h>
#include <stdarg.h>
#include <stddef.h>

#include "../libs/stb_ds.h"

#include "../utils/error.h"
#include "../utils/to.h"
#include "../utils/io.h"
#include "lexer.h"
#include "token.h"

/**
 * DO NOT use these macros outside 'tokenize'
 */
#define PUSH(ttype, len, start) \
    arrput(tkns, ((token_t) { (str_t){ start, len }, ttype, line }))

#define MATCH2CHAR(char1, char2) \
    (*i == char1 && *(i+1) == char2)

token_t *tokenize(const char *path, char *source) {

    token_t *tkns = NULL;
	char *i = source;
	int line = 1;

	while (*i != '\0') {
		/* Non-ascii chars */
		if (!isascii((unsigned char) *i)) {
			abort_at(path, line, "Character not supported: %c)", (unsigned char) *i);
		}

		if (isalpha((unsigned char) *i) || *i == '_') {
			char *start = i;
			int len = 0;
			while (isalnum((unsigned char) *i) || *i == '_') {
				len++;
				i++;
			}
			
			/* check if it's a known keyword */
			tokval keyword = strtotoken(start, len);
			if(keyword != -1) PUSH(keyword, len, start);
			else PUSH(TOK_IDENTIFIER, len, start);
            i--;
		}
		/* Strings */
		else if (*i == '"') {
			char *start = i;
			int start_line = line;
			int len = 1;
			i++;
			while (*i != '\0' && *i != '"') {
			    /* Multiline strings TODO: check if lang support """ thing */
				if (*i == '\n') abort_at(path, start_line, "String literal do not support multiline strings");
				len++;
				i++;
			}
			if (*i == '"') len++;
			else abort_at(path, start_line, "Unterminated string literal");
            arrput(tkns, ((token_t) { (str_t){ start, len }, TOK_STRING, start_line }));
		}
		else if (isdigit((unsigned char) *i)) {
			char *start = i;
			int len = 0;
			while (isdigit((unsigned char) *i)) {
				len++;
				i++;
			}
            PUSH(TOK_NUMBER, len, start);
			i--;
		}
		else if (MATCH2CHAR('=', '=')) {
            PUSH(TOK_DEQUAL, 2, i), i++;
        }
        else if (MATCH2CHAR('!', '=')) {
            PUSH(TOK_NOTEQUAL, 2, i), i++;
        }
        else if (MATCH2CHAR('<', '=')) {
            PUSH(TOK_LESSEQUAL, 2, i), i++;
        }
        else if (MATCH2CHAR('>', '=')) {
            PUSH(TOK_GREATEQUAL, 2, i), i++;
        }
        else {
			tokval symbol = chartotoken(*i);
			if (symbol != -1) {
                PUSH(symbol, 1, i);
			} else {
				switch (*i) {
                    /* Comments */
                    case '|':
                        while (*i != '\n' && *i != '\0') {
                            i++;
                        }
                        i--;
                        break;
                    /* Skip lines, tabs, etc */
                    case '\n':
                        line++;
                        break;
                    case ' ':
                    case '\t':
                    case '\r':
                        break;
                    default:
                        abort_at(path, line, "Unexpected character '%c'", *i);
				}
			}
		}
		i++;
	}

	/* End of tokens */
	PUSH(TOK_EOF, 0, NULL);

	/* 'tkns' must be freed later */
	return tkns;
}

#undef PUSH
#undef MATCH2CHAR

void lexer_init(lexer_t *lx, const char *path) {
    lx->path = path;
    lx->source = NULL;
    lx->tkns = NULL;
    lx->pos = 0;
}

void lexer_pass(lexer_t *lx) {
    lx->source = readfiletostr(lx->path);
    lx->tkns = tokenize(lx->path, lx->source);
}

void lexer_free(lexer_t *lx) {
    arrfree(lx->tkns);
    free(lx->source);
    lx->tkns = NULL;
    lx->source = NULL;
    lx->pos = 0;
}

static inline void assert_bounds(lexer_t *lx, int access_pos, const char *msg) {
	if ((int) arrlen(lx->tkns) <= access_pos || access_pos < 0) {
		abort_msg("internal: %s", msg);
	}
}

/* Never moves past the EOF token, so lexer_peek() is always valid */
void lexer_advance(lexer_t *lx) {
	if (lx->pos < (int) arrlen(lx->tkns) - 1) lx->pos++;
}

/* Offsets past the end are clamped to the EOF token */
token_t *lexer_peek_offset(lexer_t *lx, int offset) {
	int idx = lx->pos + offset;
	int last = (int) arrlen(lx->tkns) - 1;
	if (idx > last) idx = last;
	assert_bounds(lx, idx, "Peek offset accessed out of bounds");
	return &lx->tkns[idx];
}

token_t *lexer_peek(lexer_t *lx) {
	assert_bounds(lx, lx->pos, "Peek accessed out of bounds");
	return &lx->tkns[lx->pos];
}

token_t *lexer_previous(lexer_t *lx) {
	assert_bounds(lx, lx->pos - 1, "Previous accessed out of bounds");
	return &lx->tkns[lx->pos - 1];
}

int lexer_check(lexer_t *lx, int ttype) {
	return lexer_peek(lx)->ttype == ttype;
}

int lexer_match(lexer_t *lx, int argc, ...) {
	va_list args;
	va_start(args, argc);

	for (int i = 0; i < argc; i++) {
        if (lexer_check(lx, va_arg(args, int))) {
			lexer_advance(lx);
			va_end(args);
			return 1;
		}
	}

	va_end(args);
	return 0;
}

void lexer_error(lexer_t *lx, token_t *tkn, const char *msg) {
    if (tkn->ttype == TOK_EOF) {
        abort_at(lx->path, tkn->line, "at end of file: %s", msg);
    }
    abort_at(lx->path, tkn->line, "at '%.*s': %s", tkn->value.len, tkn->value.start, msg);
}

void lexer_consume(lexer_t *lx, int ttype, const char *msg) {
    if (lexer_check(lx, ttype)) {
        lexer_advance(lx);
        return;
    }
    lexer_error(lx, lexer_peek(lx), msg);
}

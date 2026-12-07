#include <string.h>
#include <ctype.h>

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
#define TKN_GREATER 62
#define TKN_QUESTION 63
#define TKN_AT 64
#define TKN_LEFTBRACKET 91
// #define TKN_BACKSLASH 92
#define TKN_RIGHTBRACKET 93
#define TKN_LEFTBRACE 123
#define TKN_RIGHTBRACE 125

#define TKN_IDENTIFIER 256
#define TKN_STRING 257
#define TKN_NUMBER 258

/* All language characters */
const char symbols[] = {
	'!', '"', '#', '$', '%', '&', '\'', '(', ')', '*', '+', ',', '-',
	'.', '/', ':', ';', '<', '=', '>', '?', '@', '[', ']', '{', '}'
};

struct token {
	int ttype;
    int line;
	int sublen;
	char *substr;
};

/* Macro reduces boiler plate */
#define push(id, len, start) \
    arrput(tkns, ((struct token) { id, line, len, start }))

struct token *tokenize(char *source) {

    struct token *tkns = NULL;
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
			    /* Multiline strings */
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
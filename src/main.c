#include <stdio.h>
#include <stdlib.h>

#define STB_DS_IMPLEMENTATION
#include "libs/stb_ds.h"
#include "token.h"
#include "ast.h"
#include "io.c"

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Usage:\n");
        printf("\t%s <file> <output>: Compiles to C code\n", argv[0]);
        return 1;
    }

    char *file = readFileToStr(argv[1]);
	token_t *tokens = tokenize(file);

	parser_t parser;
    arena_t arena;
    parser_init(&parser, tokens, &arena);

    /* TODO: glue all parser functions to build
    the ast and print it */
    
	arrfree(tokens);
	free(file);

	return 0;
}
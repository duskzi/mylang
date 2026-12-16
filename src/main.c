#include <stdio.h>
#include <stdlib.h>

#define STB_DS_IMPLEMENTATION
#include "libs/stb_ds.h"
#include "token.h"
#include "ast.h"
#include "io.h"

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Usage:\n");
        printf("\t%s <file> <output>: Compiles to C code\n", argv[0]);
        return 1;
    }

    char *file = readfiletostr(argv[1]);
	token_t *tokens = tokenize(file);

	parser_t parser;
    arena_t arena;
    arena_init(&arena, sizeof(node_t) * 1048);
    parser_init(&parser, tokens, &arena);

    node_print(expression(&parser));
    /* TODO: glue all parser functions to build
    the ast and print it */
    
	arrfree(tokens);
	free(file);

	return 0;
}
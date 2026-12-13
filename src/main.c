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

	while(!check(tokens, TKN_EOF)) {
		sstrputs(&peek(tokens)->value);
		advance(tokens);
	}

	arrfree(tokens);
	free(file);

	return 0;
}

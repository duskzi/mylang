#include <stdio.h>
#include <stdlib.h>

#define STB_DS_IMPLEMENTATION
#include "libs/stb_ds.h"
#include "token.h"
#include "io.c"

int main(int argc, char *argv[]) {

    if(argc != 2) {
        printf("Usage:\n");
        printf("\t%s <file> <output>: Compiles to C\n", argv[0]);
        //printf("\tbarracuda <file> -b <output>: Generate compiled binary\n");
        return 1;
    }

    char *file = readFileToStr(argv[1]);
	token_t *tokens = tokenize(file);

	while(!check(tokens, TKN_EOF)) {
		printf("Type: %3d | Length: %2d | Substring: \"%.*s\"\n",
		       tokens[getidx(tokens)].ttype,
		       tokens[getidx(tokens)].sublen,
		       tokens[getidx(tokens)].sublen,
		       tokens[getidx(tokens)].substr);
		
		advance(tokens);
	}

	arrfree(tokens);
	free(file);

	return 0;
}

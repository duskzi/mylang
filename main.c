#include <stdio.h>
#include <stdlib.h>
#include "token.c"
#include "io.c"
#define STB_DS_IMPLEMENTATION
#include "libs/stb_ds.h"

int main(int argc, char *argv[]) {

    if(argc != 2) {
        printf("Usage:\n");
        //printf("\tbarracuda <file>: Compile and run <file>\n");
        printf("\tbarracuda <file> <output>: Compiles to C\n");
        //printf("\tbarracuda <file> -b <output>: Generate compiled binary\n");
        return 1;
    }

    char *file = readFileToStr(argv[1]);
	struct token *tokens = tokenize(file);

	for (int idx = 0; tokens[idx].ttype != TKN_EOF; idx++) {
		printf("Type: %3d | Length: %2d | Substring: \"%.*s\"\n",
		       tokens[idx].ttype,
		       tokens[idx].sublen,
		       tokens[idx].sublen,
		       tokens[idx].substr);
	}

	arrfree(tokens);
	free(file);

	return 0;
}

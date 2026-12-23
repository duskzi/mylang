#ifndef MYLANG_GEN_H
#define MYLANG_GEN_H

#include <stdio.h>

#include "parser.h"

#define MYLANG_INDENTATION "    "
//#define MYLANG_INDENTATION "\t"

typedef struct codegen codegen_t;

struct codegen {
    FILE *out;
    int indent; 
};

void codegen_init(codegen_t *cg, FILE *out);
void generate(codegen_t *cg, node_t *ast);

#endif /* MYLANG_GEN_H */
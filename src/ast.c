typedef struct node node_t;

typedef enum {
    N_NUMBER,
    N_IDENT,
    N_BINOP,
    N_UNARY,
} 
nodekind_e;


struct node {
    
    nodekind_e kind;
    token_t *tok;

    union {
        struct { long value; }                      number;
        struct { const char *name; int len; }       ident;
        struct { int op; node_t *left, *right; }    binop;
        struct { int op; node_t *operand; }         unary;
    };
};
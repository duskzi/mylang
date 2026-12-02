typedef struct node Node;

enum nodekind {
    N_NUMBER,
    N_TAG,
    N_IDENT,
    N_BINOP,
    N_UNARY,
};

struct node {
    
    enum nodekind kind;
    struct token *tok;

    union {
        struct { long value; }                       number;
        struct { const char *name; int len; }        tag;
        struct { const char *name; int len; }        ident;
        struct { int op; Node *left, *right; }       binop;
        struct { int op; Node *operand; }            unary;
    };
};
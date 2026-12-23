#ifndef MYLANG_TYPES_H
#define MYLANG_TYPES_H
#include "xmacro.h"
#include "../utils/sstr.h"

/* Max number of user defined types/*/
#define MAX_USER_TYPES 256

/* X(name, kind, cname) */
#define TYPETABLE(X)                     \
    X("bool",  T_BOOL,   "int")          \
    X("int",   T_INT,    "int")          \
    X("float", T_FLOAT,  "float")        \
    X("str",   T_STRING, "const char *")  

#define MAX_DATA_FIELD_NUM 16

typedef enum {
    TK_PRIMITIVE,
    TK_CLASS,
    TK_COLLECTION,
}
typekind_e; 

typedef struct type type_t;
typedef enum {
    T_INVALID,
    #define TYPE_ENUM(name, kind, cname) kind,
        TYPETABLE(TYPE_ENUM)
    #undef TYPE_ENUM
}
type_e;

struct type {
    union {
        struct { str_t name; const char *cname; } primitive;
    };
    
    type_t *next; /* for multiple fields e.g.: data { str name; int age; } */
    typekind_e kind;
};


#endif /* MYLANG_TYPES_H */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_DS_IMPLEMENTATION
#include "libs/stb_ds.h"
#include "compiler/lexer.h"
#include "compiler/parser.h"
#include "compiler/codegen.h"
#include "compiler/validate.h"
#include "utils/colors.h"

#define CACTO_VERSION "1.0.0"
#define CACTO_STAGE "unstable"
#define CACTO_ARENA_SIZE 2048

/* Cross-platform shell commands */
#ifdef _WIN32
    #define MKDIR_CMD "if not exist .temp mkdir .temp"
    #define RMDIR_CMD "rmdir /s /q .temp"
    #define RUN_CMD   ".temp\\out.exe"
#else
    #define MKDIR_CMD "mkdir -p .temp"
    #define RMDIR_CMD "rm -rf .temp"
    #define RUN_CMD   "./.temp/out"
#endif

/* static helpers */
static void print_logo(void);
static void print_help(const char *self);
static int emit_c(char *srcpath, const char *outpath);
static int compile_and_run(char *srcpath);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_help(argv[0]);
        return 1;
    }

    const char *cmd = argv[1];

    if (strcmp(cmd, "--help") == 0 && argc == 2) {
        print_logo();
        print_help(argv[0]);
        return 0;
    }
    
    if (strcmp(cmd, "--version") == 0 && argc == 2) {
        printf("cactoc %s %s\n", CACTO_STAGE, CACTO_VERSION);
        return 0;
    }

    if (strcmp(cmd, "--run") == 0 && argc == 3) {
        print_logo();
        return compile_and_run(argv[2]);
    }

    if (strcmp(cmd, "--compile") == 0 && argc == 4) {
        print_logo();
        return emit_c(argv[2], argv[3]);
    }

    if (argc == 2 && cmd[0] != '-') {
        print_logo();
        return compile_and_run(argv[1]);
    }

    fprintf(stderr, "error: unknown command or wrong number of arguments\n\n");
    print_help(argv[0]);
    return 1;
}

/* implementation */
static void print_logo(void) {
    printf(PINK BOLD "*" GREEN "C" RESET BOLD "acto Compiler " CACTO_VERSION RESET "\n");
}

static void print_help(const char *self) {
    
    /* Find the last '/' or '\' in the path */
    const char *slash = strrchr(self, '/');
    const char *backslash = strrchr(self, '\\');
    const char *prog = self;

    if (slash && backslash) {
        prog = (slash > backslash ? slash : backslash) + 1;
    } else if (slash) {
        prog = slash + 1;
    } else if (backslash) {
        prog = backslash + 1;
    }

    puts(RED "WARNING: " RESET "make sure you have gcc installed!");
    printf("Usage:\n");
    printf("  %s <source.cacto>                    Compile and run\n", prog);
    printf("  %s --run <source.cacto>              Compile and run\n", prog);
    printf("  %s --compile <source.cacto> <out.c>  Compiles to C\n", prog);
    printf("  %s --version                         Print compiler version\n", prog);
    printf("  %s --help                            Show this help\n", prog);
}

/* Cacto source -> C file. Returns 0 on success. */
static int emit_c(char *srcpath, const char *outpath) {
    lexer_t lexer;
    lexer_init(&lexer, srcpath);
    lexer_pass(&lexer);

    arena_t arena;
    arena_init(&arena, sizeof(node_t) * CACTO_ARENA_SIZE);

    parser_t parser;
    parser_init(&parser, &lexer, &arena);
    node_t *ast = program(&parser);

    /* NOTE: Validate also alloc type data */
    validate(ast, lexer.path);

    int status = 0;
    FILE *out = fopen(outpath, "w");
    if (!out) {
        perror(outpath);
        status = 1;
    } else {
        codegen_t codegen;
        codegen_init(&codegen, out);
        generate(&codegen, ast);
        fclose(out);
    }

    arena_free(&arena);
    lexer_free(&lexer);
    return status;
}

static int compile_and_run(char *srcpath) {
    system(MKDIR_CMD);

    if (emit_c(srcpath, ".temp/out.c") != 0) {
        system(RMDIR_CMD);
        return 1;
    }

    if (system("gcc .temp/out.c -o .temp/out") != 0) {
        fprintf(stderr, "error: C compilation failed\n");
        system(RMDIR_CMD);
        return 1;
    }

    int code = system(RUN_CMD);
    system(RMDIR_CMD);
    return code;
}

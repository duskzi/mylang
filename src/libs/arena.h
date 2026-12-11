#ifndef MYLANG_ARENA_H
#define MYLANG_ARENA_H

#include <stddef.h>

typedef struct arena arena_t;

struct arena {
    void *data;
    size_t pos, cap;
};

void arena_init(arena_t *arena, size_t capacity);
void *arena_alloc(arena_t *arena, size_t size);
void arena_free(arena_t *arena);

#endif /* MYLANG_ARENA_H */ 
#include <stddef.h>

#ifndef MYLANG_ARENA_H
#define MYLANG_ARENA_H

typedef arena_t struct arena;

struct arena {
    void *data;
    size_t pos, cap;
};

arena_config(arena_t *a, size_t capacity);
arena_alloc(arena_t *a, size_t size);
arena_free(arena_t *a);

#endif /* MYLANG_ARENA_H */ 
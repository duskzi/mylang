#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "arena.h"

typedef struct hmobj {
    void *value;
    const char *key;
} hmobj_t;

typedef struct hmap {
    hmobj_t **objects;
    arena_t *arena;
    size_t capacity;
    size_t currentsize;
} hm_t;

uint32_t fnv1a(const char *str);
void hmap_init(hm_t *hm, arena_t *arena, size_t capacity);
void hmap_set(hm_t *hm, const char *key, void *value);
void *hmap_get(hm_t *hm, const char *key);
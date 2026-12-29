#ifndef MYLANG_HASH_H
#define MYLANG_HASH_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "hashtable.h"
#include "error.h"
#include "arena.h"

typedef struct hmap hm_t;
typedef struct hmobj hmobj_t;

struct hmobj {
    void *value;
    const char *key;
};

struct hmap {
    hmobj_t **objects;
    arena_t *arena;
    size_t capacity;
    size_t currentsize;
};

#define FNV_OFFSET_BASIS    2166136261u
#define FNV_PRIME           16777619u
uint32_t fnv1a(const char *str)
{
    uint32_t hm = FNV_OFFSET_BASIS;

    while (*str) {
        hm ^= (uint8_t)*str++;
        hm *= FNV_PRIME;
    }

    return hm;
}

void hmap_init(hm_t *hm, arena_t *arena, size_t capacity) {
    hm->objects = arena_alloc(arena, capacity);

    /* TODO: find if I can memset that shit */
    for (size_t i = 0; i < capacity; i++) {
        hm->objects[i] = NULL;
    }

    hm->arena = arena;
    hm->capacity = capacity;
    hm->currentsize = 0;
}

void hmap_set(hm_t *hm, const char *key, void *value) {
    
    if(hm->currentsize >= hm->capacity)
        abort_msg("hashmap capacity exceeded");
    
    int32_t hash = fnv1a(key) % hm->capacity;
    while(hm->objects[hash] != NULL) {
        hash++;
    }

    hm->objects[hash] = arena_alloc(hm->arena, sizeof(hmobj_t));
    hm->objects[hash]->key = key;
    hm->objects[hash]->value = value;
}

void *hmap_get(hm_t *hm, char *key) {
    int32_t hash = fnv1a(key) % hm->capacity;
    while(hash < hm->capacity) {

        if(strcmp(key, hm->objects[hash]->key) == 0) {
            return hm->objects[hash]->value;
        }
    }
}
void hmap_rm(hm_t *hm, char *key);

#endif /* MYLANG_HASH_H */ 
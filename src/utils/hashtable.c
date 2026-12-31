#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "error.h"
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

#define FNV_OFFSET_BASIS    2166136261u
#define FNV_PRIME           16777619u

uint32_t fnv1a(const char *str) {
    uint32_t hm = FNV_OFFSET_BASIS;
    while (*str) {
        hm ^= (uint8_t)*str++;
        hm *= FNV_PRIME;
    }
    return hm;
}

void hmap_init(hm_t *hm, arena_t *arena, size_t capacity) {
    size_t bytes = sizeof(hmobj_t *) * capacity;
    hm->objects = arena_alloc(arena, bytes);
    memset(hm->objects, 0, bytes);

    hm->arena = arena;
    hm->capacity = capacity;
    hm->currentsize = 0;
}

void hmap_set(hm_t *hm, const char *key, void *value) {
    if (hm->currentsize >= hm->capacity) {
        abort_msg("hashmap capacity exceeded");
    }

    size_t hash = fnv1a(key) % hm->capacity;

    for (size_t i = 0; i < hm->capacity; i++) {
        size_t idx = (hash + i) % hm->capacity;
        hmobj_t *slot = hm->objects[idx];

        if (slot == NULL) {
            hmobj_t *entry = arena_alloc(hm->arena, sizeof(hmobj_t));
            entry->key = key;
            entry->value = value;
            hm->objects[idx] = entry;
            hm->currentsize++;
            return;
        }

        if (strcmp(slot->key, key) == 0) {
            slot->value = value;
            return;
        }
    }
}

void *hmap_get(hm_t *hm, const char *key) {
    size_t hash = fnv1a(key) % hm->capacity;

    for (size_t i = 0; i < hm->capacity; i++) {
        size_t idx = (hash + i) % hm->capacity;
        hmobj_t *slot = hm->objects[idx];

        if (slot == NULL) {
            return NULL;
        }
        if (strcmp(key, slot->key) == 0) {
            return slot->value;
        }
    }
    return NULL;
}
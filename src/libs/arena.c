#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

#include "arena.h"

void arena_init(arena_t *arena, size_t capacity) {
    arena->data = mmap(NULL, capacity, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);

    if(arena->data == MAP_FAILED) {
        perror("Failed reserving virtual memory");
        exit(1);
    }

    arena->pos = 0;
    arena->cap = capacity;
}

void *arena_alloc(arena_t *arena, size_t size) {
    if(arena->pos + size > arena->cap) {
        printf("Requested arena alloc size exceeds arena capacity");
        exit(1);
    }

    void* pointer = arena->data + arena->pos;
    arena->pos += size;
    return pointer;
}

void arena_free(arena_t *arena) {
    if(munmap(arena->data, arena->cap) == -1) {
        perror("Failed unmapping memory");
        exit(1);
    }
}
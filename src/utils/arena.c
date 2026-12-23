#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
#else
    #include <sys/mman.h>
#endif

#include "arena.h"
#include "error.h"

void arena_init(arena_t *arena, size_t capacity) {
#ifdef _WIN32
    arena->data = VirtualAlloc(NULL, capacity, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

    if (arena->data == NULL) {
        abort_msg("Failed reserving %zu bytes of virtual memory: error %lu",
                  capacity, GetLastError());
    }
#else
    arena->data = mmap(NULL, capacity, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);

    if (arena->data == MAP_FAILED) {
        abort_errno("Failed reserving %zu bytes of virtual memory", capacity);
    }
#endif

    arena->pos = 0;
    arena->cap = capacity;
}

void *arena_alloc(arena_t *arena, size_t size) {
    if (arena->pos + size > arena->cap) {
        abort_msg("Arena out of memory: requested %zu bytes with %zu of %zu used",
                  size, arena->pos, arena->cap);
    }

    void *pointer = (char *) arena->data + arena->pos;
    arena->pos += size;
    return pointer;
}

void arena_free(arena_t *arena) {
#ifdef _WIN32
    // Com MEM_RELEASE, o tamanho (dwSize) DEVE ser obrigatoriamente 0
    if (!VirtualFree(arena->data, 0, MEM_RELEASE)) {
        abort_msg("Failed unmapping arena memory (error %lu)", GetLastError());
    }
#else
    if (munmap(arena->data, arena->cap) == -1) {
        abort_errno("Failed unmapping arena memory");
    }
#endif
}
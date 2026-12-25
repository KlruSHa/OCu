#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

#define LEVELS 32

typedef struct Block {
    size_t size;
    struct Block *next;
} Block;

typedef struct {
    char *memory;
    size_t size;
    Block *list[LEVELS];
} Allocator;

Allocator *createMemoryAllocator(void *memory, size_t size);

void *best_alloc(Allocator *a, size_t size);
void best_free(Allocator *a, void *ptr);

void *buddy_alloc(Allocator *a, size_t size);
void buddy_free(Allocator *a, void *ptr);

#endif

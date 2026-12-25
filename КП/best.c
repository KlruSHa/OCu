#include "allocator.h"

void *best_alloc(Allocator *a, size_t size)
{
    if (size == 0 || size > a->size - sizeof(Block))
        return NULL;

    size_t need = size + sizeof(Block);
    if (need % sizeof(Block) != 0)
        need += sizeof(Block) - need % sizeof(Block);

    Block *best = NULL;
    Block *before = NULL;
    Block *prev = NULL;
    Block *p = a->list[0];
    while (p != NULL) {
        if (p->size >= need && (best == NULL || p->size < best->size)) {
            best = p;
            before = prev;
            if (p->size == need)
                break;
        }
        prev = p;
        p = p->next;
    }
    if (best == NULL)
        return NULL;

    Block *next = best->next;
    if (best->size - need >= 2 * sizeof(Block)) {
        Block *rest = (Block *)((char *)best + need);
        rest->size = best->size - need;
        rest->next = next;
        next = rest;
        best->size = need;
    }
    if (before == NULL)
        a->list[0] = next;
    else
        before->next = next;

    return best + 1;
}

void best_free(Allocator *a, void *ptr)
{
    if (ptr == NULL)
        return;
    Block *block = (Block *)ptr - 1;
    Block *prev = NULL;
    Block *p = a->list[0];

    // Свободные блоки храним в порядке их адресов
    while (p != NULL && (char *)p < (char *)block) {
        prev = p;
        p = p->next;
    }
    block->next = p;
    if (prev == NULL)
        a->list[0] = block;
    else
        prev->next = block;

    if (p != NULL && (char *)block + block->size == (char *)p) {
        block->size += p->size;
        block->next = p->next;
    }
    if (prev != NULL && (char *)prev + prev->size == (char *)block) {
        prev->size += block->size;
        prev->next = block->next;
    }
}

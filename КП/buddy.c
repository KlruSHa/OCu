#include "allocator.h"

void *buddy_alloc(Allocator *a, size_t size)
{
    if (size == 0 || size > a->size - sizeof(Block))
        return NULL;

    size_t need = size + sizeof(Block);
    int level = 0;
    size_t n = a->size;
    while (n / 2 >= need) {
        n /= 2;
        level++;
    }

    int i = level;
    while (i >= 0 && a->list[i] == NULL)
        i--;
    if (i < 0)
        return NULL;

    Block *block = a->list[i];
    a->list[i] = block->next;
    while (i < level) {
        i++;
        block->size /= 2;
        Block *right = (Block *)((char *)block + block->size);
        right->size = block->size;
        right->next = a->list[i];
        a->list[i] = right;
    }
    return block + 1;
}

void buddy_free(Allocator *a, void *ptr)
{
    if (ptr == NULL)
        return;
    Block *block = (Block *)ptr - 1;
    int i = 0;
    size_t n = a->size;
    while (n > block->size) {
        n /= 2;
        i++;
    }

    while (i > 0) {
        size_t offset = (char *)block - a->memory;
        // У чётного блока двойник справа, у нечётного слева
        size_t pair;
        if ((offset / n) % 2 == 0)
            pair = offset + n;
        else
            pair = offset - n;

        Block *prev = NULL;
        Block *p = a->list[i];
        while (p != NULL && (char *)p != a->memory + pair) {
            prev = p;
            p = p->next;
        }
        if (p == NULL)
            break;

        if (prev == NULL)
            a->list[i] = p->next;
        else
            prev->next = p->next;
        if (pair < offset)
            block = p;
        n *= 2;
        block->size = n;
        i--;
    }
    block->next = a->list[i];
    a->list[i] = block;
}

#include <stdlib.h>
#include "allocator.h"

Allocator *createMemoryAllocator(void *memory, size_t size)
{
    if (memory == NULL || size < 2 * sizeof(Block))
        return NULL;

    // Для двойников весь участок должен делиться пополам до минимального блока
    size_t n = size;
    int level = 0;
    while (n > 2 * sizeof(Block)) {
        if (n % 2 != 0)
            return NULL;
        n /= 2;
        level++;
    }
    if (n != 2 * sizeof(Block) || level >= LEVELS)
        return NULL;

    Allocator *a = calloc(1, sizeof(Allocator));
    if (a == NULL)
        return NULL;

    a->memory = memory;
    a->size = size;
    Block *first = memory;
    first->size = size;
    first->next = NULL;
    a->list[0] = first;
    return a;
}

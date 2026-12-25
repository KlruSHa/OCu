#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "allocator.h"

#define SIZE 4096

int test_best(Allocator *a)
{
    if (best_alloc(a, 0) != NULL || best_alloc(a, SIZE) != NULL)
        return 0;
    void *large = best_alloc(a, 256);
    char *x = best_alloc(a, 64);
    void *small = best_alloc(a, 96);
    char *y = best_alloc(a, 64);
    if (!large || !x || !small || !y)
        return 0;
    memset(x, 'X', 64);
    memset(y, 'Y', 64);

    best_free(a, large);
    best_free(a, small);
    void *p = best_alloc(a, 80);
    if (p != small)
        return 0;
    memset(p, 'Z', 80);
    for (int i = 0; i < 64; i++) {
        if (x[i] != 'X' || y[i] != 'Y')
            return 0;
    }
    best_free(a, x);
    best_free(a, p);
    best_free(a, y);

    p = best_alloc(a, SIZE - sizeof(Block));
    if (p == NULL || best_alloc(a, 1) != NULL)
        return 0;
    best_free(a, p);
    return 1;
}

int test_buddy(Allocator *a)
{
    if (buddy_alloc(a, 0) != NULL || buddy_alloc(a, SIZE) != NULL)
        return 0;
    char *p[4];
    for (int i = 0; i < 4; i++) {
        p[i] = buddy_alloc(a, 900);
        if (p[i] == NULL)
            return 0;
        memset(p[i], i + 1, 900);
    }
    if (buddy_alloc(a, 1) != NULL)
        return 0;

    // Два средних блока соседние, но у них разные двойники
    buddy_free(a, p[1]);
    buddy_free(a, p[2]);
    if (buddy_alloc(a, 1500) != NULL)
        return 0;
    for (int i = 0; i < 900; i++) {
        if (p[0][i] != 1 || p[3][i] != 4)
            return 0;
    }

    buddy_free(a, p[0]);
    void *half = buddy_alloc(a, 1500);
    if (half == NULL)
        return 0;
    buddy_free(a, half);
    buddy_free(a, p[3]);

    void *all = buddy_alloc(a, SIZE - sizeof(Block));
    if (all == NULL)
        return 0;
    buddy_free(a, all);
    return 1;
}

int main()
{
    void *memory = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    Allocator *a = createMemoryAllocator(memory, SIZE);
    int first = 0, second = 0;
    if (a != NULL) {
        first = test_best(a);
        free(a);
    }
    a = createMemoryAllocator(memory, SIZE);
    if (a != NULL) {
        second = test_buddy(a);
        free(a);
    }
    if (munmap(memory, SIZE) == -1) {
        perror("munmap");
        return 1;
    }
    printf("Best Fit: %s\n", first ? "OK" : "FAIL");
    printf("Buddy: %s\n", second ? "OK" : "FAIL");
    if (!first || !second)
        return 1;
    return 0;
}

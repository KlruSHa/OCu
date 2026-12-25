#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <time.h>
#include "allocator.h"

#define POOL (1024 * 1024)
#define REPEATS 100

static int sizes[POOL / 16];
static int order[1024];
static void *blocks[POOL / 16];

void prepare(int size, int n)
{
    for (int i = 0; i < POOL / 16; i++) {
        if (size == 0)
            sizes[i] = 32 + rand() % 993;
        else
            sizes[i] = size;
    }

    // Порядок освобождения одинаковый для обоих алгоритмов
    for (int i = 0; i < n; i++)
        order[i] = i;
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }
}

int measure(Allocator *a, int buddy, int n)
{
    int count = 0;
    size_t used = 0;
    while (count < POOL / 16) {
        void *p;
        if (buddy)
            p = buddy_alloc(a, sizes[count]);
        else
            p = best_alloc(a, sizes[count]);
        if (p == NULL)
            break;
        blocks[count] = p;
        used += sizes[count];
        count++;
    }

    for (int i = count - 1; i >= 0; i--) {
        if (buddy)
            buddy_free(a, blocks[i]);
        else
            best_free(a, blocks[i]);
    }

    if (count < n)
        return 0;

    clock_t alloc_time = 0;
    clock_t free_time = 0;
    for (int k = 0; k < REPEATS; k++) {
        clock_t start = clock();
        for (int i = 0; i < n; i++) {
            if (buddy)
                blocks[i] = buddy_alloc(a, sizes[i]);
            else
                blocks[i] = best_alloc(a, sizes[i]);
            if (blocks[i] == NULL)
                return 0;
        }
        clock_t mid = clock();
        for (int i = 0; i < n; i++) {
            int j = order[i];
            if (buddy)
                buddy_free(a, blocks[j]);
            else
                best_free(a, blocks[j]);
        }
        clock_t end = clock();
        if (start == -1 || mid == -1 || end == -1)
            return 0;

        alloc_time += mid - start;
        free_time += end - mid;
    }

    double ns = 1e9 / CLOCKS_PER_SEC / REPEATS / n;
    if (buddy)
        printf("Buddy     ");
    else
        printf("Best Fit  ");
    printf("%6d %9zu %8.2f%% %10.1f %10.1f\n", count, used, 100.0 * used / POOL, alloc_time * ns, free_time * ns);
    return 1;
}

int main()
{
    void *memory = mmap(NULL, POOL, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    srand(21);
    int sizes_to_test[] = {64, 0, 4096};
    int batches[] = {1024, 512, 96};
    int ok = 1;
    for (int i = 0; i < 3 && ok; i++) {
        int size = sizes_to_test[i];
        int n = batches[i];
        prepare(size, n);
        if (size == 0)
            printf("\nЗапросы от 32 до 1024 байт");
        else
            printf("\nЗапросы по %d байт", size);
        printf(", в серии %d операций\n", n);
        printf("Метод      Блоки     Байты     Доля   alloc, нс   free, нс\n");

        for (int j = 0; j < 2 && ok; j++) {
            Allocator *a = createMemoryAllocator(memory, POOL);
            if (a == NULL) {
                puts("Не удалось создать аллокатор");
                ok = 0;
                break;
            }
            ok = measure(a, j, n);
            free(a);
        }
    }
    if (munmap(memory, POOL) == -1) {
        perror("munmap");
        return 1;
    }
    if (!ok) {
        puts("Ошибка измерения");
        return 1;
    }
    return 0;
}

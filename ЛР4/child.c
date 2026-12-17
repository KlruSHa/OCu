#include <stdio.h>
#include "box.h"

int main()
{
    Box *box = map_box(0, 0);
    while (1) {
        sem_wait(&box->full);
        long n = box->len;
        if (n == 0)
            break;

        Box *data = map_box(0, n);
        long len = n;
        while (len > 0 && (data->line[len - 1] == '\n' || data->line[len - 1] == '\r'))
            len--;

        for (long i = len - 1; i >= 0; i--)
            putchar(data->line[i]);
        putchar('\n');

        unmap_box(data, n);
        sem_post(&box->empty);
    }
    unmap_box(box, 0);
    return 0;
}

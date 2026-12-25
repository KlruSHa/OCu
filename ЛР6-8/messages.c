#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/msg.h>
#include "network.h"

long long now_ms()
{
    struct timeval t;
    if (gettimeofday(&t, NULL) == -1) {
        perror("gettimeofday");
        exit(1);
    }
    return t.tv_sec * 1000LL + t.tv_usec / 1000;
}

int send_next(Request *r)
{
    r->depth--;
    int queue = r->path[r->depth];
    // Три числа перед маршрутом и оставшиеся адреса
    int size = (3 + r->depth) * sizeof(int);
    return msgsnd(queue, r, size, IPC_NOWAIT);
}

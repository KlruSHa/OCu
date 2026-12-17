#include <stdlib.h>
#include "game.h"

int roll(unsigned int *seed)
{
    return rand_r(seed) % 6 + 1;
}

void *play(void *arg)
{
    struct Task *task = arg;
    unsigned int seed = task->seed;

    for (int i = 0; i < task->count; i++) {
        long long a = task->score1;
        long long b = task->score2;

        for (int j = 0; j < task->rounds; j++) {
            a += roll(&seed) + roll(&seed);
            b += roll(&seed) + roll(&seed);
        }

        if (a > b)
            task->wins1++;
        else if (a < b)
            task->wins2++;
    }

    return NULL;
}

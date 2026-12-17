#ifndef GAME_H
#define GAME_H

#include <pthread.h>

struct Task {
    int rounds, score1, score2;
    int count;
    unsigned int seed;
    int wins1, wins2;
    pthread_t id;
};

void *play(void *arg);

#endif

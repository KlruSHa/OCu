#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "game.h"

int main(int argc, char *argv[])
{
    if (argc != 8 || strcmp(argv[1], "-t") != 0) {
        printf("Запуск: ./dice -t потоки K тур счет1 счет2 эксперименты\n");
        return 1;
    }

    int t = atoi(argv[2]);
    int k = atoi(argv[3]);
    int round = atoi(argv[4]);
    int a = atoi(argv[5]);
    int b = atoi(argv[6]);
    int n = atoi(argv[7]);

    if (t < 1 || n < 1 || round < 1 || round > k) {
        printf("Проверьте число потоков, туров и экспериментов\n");
        return 1;
    }
    if (t > n)
        t = n;

    struct Task *tasks = calloc(t, sizeof(struct Task));
    if (tasks == NULL) {
        perror("calloc");
        return 1;
    }

    for (int i = 0; i < t; i++) {
        tasks[i].rounds = k - round + 1;
        tasks[i].score1 = a;
        tasks[i].score2 = b;
        tasks[i].seed = 1234 + i;
        tasks[i].count = n / t;
        if (i < n % t)
            tasks[i].count++;
    }

    // Первую часть считает основной поток
    tasks[0].id = pthread_self();
    for (int i = 1; i < t; i++)
        pthread_create(&tasks[i].id, NULL, play, &tasks[i]);

    play(&tasks[0]);

    for (int i = 1; i < t; i++)
        pthread_join(tasks[i].id, NULL);

    int wins1 = 0;
    int wins2 = 0;
    printf("PID=%d, потоков: %d\n", getpid(), t);
    for (int i = 0; i < t; i++) {
        printf("pthread=%lu, экспериментов: %d\n", tasks[i].id, tasks[i].count);
        wins1 += tasks[i].wins1;
        wins2 += tasks[i].wins2;
    }
    int draws = n - wins1 - wins2;
    double percent = 100.0 / n;
    printf("Игрок 1: %d (%.3f%%)\n", wins1, wins1 * percent);
    printf("Игрок 2: %d (%.3f%%)\n", wins2, wins2 * percent);
    printf("Ничья:   %d (%.3f%%)\n", draws, draws * percent);

    free(tasks);
    return 0;
}

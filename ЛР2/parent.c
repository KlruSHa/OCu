#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include "process.h"

int main()
{
    char name[2][256];
    for (int i = 0; i < 2; i++) {
        if (fgets(name[i], sizeof(name[i]), stdin) == NULL)
            return 1;
    }

    int out[2];
    int pid[2];
    for (int i = 0; i < 2; i++)
        pid[i] = start_child(name[i], out, i);

    printf("parent PID=%d, child1 PID=%d, child2 PID=%d\n", getpid(), pid[0], pid[1]);
    srand(time(NULL));
    char *line = NULL;
    size_t size = 0;
    long n = getline(&line, &size, stdin);
    while (n > 0) {
        int i = 0;
        if (rand() % 100 >= 80)
            i = 1;

        write(out[i], line, n);
        n = getline(&line, &size, stdin);
    }
    free(line);

    close(out[0]);
    close(out[1]);
    wait(NULL);
    wait(NULL);
    return 0;
}

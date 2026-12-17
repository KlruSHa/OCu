#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include "process.h"
#include "box.h"

int main()
{
    char name[2][256];
    for (int i = 0; i < 2; i++) {
        if (fgets(name[i], sizeof(name[i]), stdin) == NULL)
            return 1;
    }

    int pid[2], fd[2];
    Box *box[2];
    for (int i = 0; i < 2; i++) {
        fd[i] = create_file();
        box[i] = map_box(fd[i], 0);
        sem_init(&box[i]->empty, 1, 1);
        sem_init(&box[i]->full, 1, 0);
        pid[i] = start_child(name[i], fd, i);
    }

    printf("parent PID=%d, child1 PID=%d, child2 PID=%d\n", getpid(), pid[0], pid[1]);
    srand(time(NULL));
    char *line = NULL;
    size_t size = 0;
    long n = getline(&line, &size, stdin);
    while (n > 0) {
        int i = 0;
        if (rand() % 100 >= 80)
            i = 1;

        send_line(fd[i], box[i], line, n);
        n = getline(&line, &size, stdin);
    }
    free(line);

    for (int i = 0; i < 2; i++)
        send_line(fd[i], box[i], NULL, 0);

    for (int i = 0; i < 2; i++) {
        waitpid(pid[i], NULL, 0);
        sem_destroy(&box[i]->empty);
        sem_destroy(&box[i]->full);
        unmap_box(box[i], 0);
        close(fd[i]);
    }
    return 0;
}

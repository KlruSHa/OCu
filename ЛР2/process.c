#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "process.h"

int start_child(char *name, int out[], int i)
{
    name[strcspn(name, "\r\n")] = 0;
    int file = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    int p[2];
    pipe(p);
    int pid = fork();

    if (pid == 0) {
        close(p[1]);
        // Второй процесс унаследовал и первый канал
        if (i == 1)
            close(out[0]);
        dup2(p[0], 0);
        dup2(file, 1);
        close(p[0]);
        close(file);
        execl("./child", "child", NULL);
        _exit(1);
    }

    close(file);
    close(p[0]);
    out[i] = p[1];
    return pid;
}

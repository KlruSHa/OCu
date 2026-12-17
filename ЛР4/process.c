#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "process.h"

int start_child(char *name, int fd[], int i)
{
    name[strcspn(name, "\r\n")] = 0;
    int file = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    int pid = fork();

    if (pid == 0) {
        if (i == 1)
            close(fd[0]);
        dup2(fd[i], 0);
        dup2(file, 1);
        close(fd[i]);
        close(file);
        execl("./child", "child", NULL);
        _exit(1);
    }

    close(file);
    return pid;
}

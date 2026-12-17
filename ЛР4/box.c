#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include "box.h"

int create_file()
{
    char path[] = "/tmp/lr4XXXXXX";
    int fd = mkstemp(path);
    unlink(path);
    ftruncate(fd, sizeof(Box));
    return fd;
}

Box *map_box(int fd, long n)
{
    return mmap(NULL, sizeof(Box) + n, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
}

void unmap_box(Box *box, long n)
{
    munmap(box, sizeof(Box) + n);
}

void send_line(int fd, Box *box, char *line, long n)
{
    sem_wait(&box->empty);
    box->len = n;
    if (n > 0) {
        // За заголовком оставляем место для строки
        ftruncate(fd, sizeof(Box) + n);
        Box *data = map_box(fd, n);
        memcpy(data->line, line, n);
        unmap_box(data, n);
    }
    sem_post(&box->full);
}

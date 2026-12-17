#include <semaphore.h>

typedef struct {
    sem_t empty;
    sem_t full;
    long len;
    char line[];
} Box;

int create_file();
Box *map_box(int fd, long n);
void unmap_box(Box *box, long n);
void send_line(int fd, Box *box, char *line, long n);

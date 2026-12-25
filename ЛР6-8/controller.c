#include <stdio.h>
#include <signal.h>
#include <poll.h>
#include <unistd.h>
#include <errno.h>
#include "network.h"

static volatile sig_atomic_t stop;

void interrupt(int sig)
{
    stop = sig;
}

void process_line(char *line, int len)
{
    if (len == 128) {
        puts("Error: Command too long");
        return;
    }
    line[len] = 0;
    if (command(line))
        stop = 1;
}

int main()
{
    if (signal(SIGINT, interrupt) == SIG_ERR || signal(SIGTERM, interrupt) == SIG_ERR) {
        perror("signal");
        return 1;
    }
    if (init_tree() == -1)
        return 1;

    setbuf(stdout, NULL);
    fprintf(stderr, "Controller PID=%d\n", getpid());
    struct pollfd input = {0, POLLIN, 0};
    char line[128];
    int len = 0;

    while (!stop) {
        check_nodes();
        // Проверяем узлы и тогда, когда пользователь молчит
        int ready = poll(&input, 1, delay_ms());
        if (ready == -1) {
            if (errno == EINTR)
                continue;
            perror("poll");
            break;
        }
        if (ready == 0)
            continue;

        char buf[256];
        int n = read(0, buf, sizeof(buf));
        if (n == -1) {
            if (errno == EINTR)
                continue;
            perror("read");
            break;
        }
        if (n == 0) {
            if (len > 0) {
                process_line(line, len);
            }
            break;
        }
        for (int i = 0; i < n && !stop; i++) {
            if (buf[i] == '\n') {
                process_line(line, len);
                len = 0;
            } else if (len < 128) {
                line[len] = buf[i];
                len++;
            }
        }
    }
    finish();
    return 0;
}

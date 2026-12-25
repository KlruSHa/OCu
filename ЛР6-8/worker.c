#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/msg.h>
#include "network.h"

int worker(int id, int queue, int answers, int interval)
{
    long long total = 0;
    long long start = 0;
    long long next = now_ms() + interval;
    Reply reply;
    reply.pid = getpid();

    while (1) {
        long long now = now_ms();
        if (interval > 0 && now >= next) {
            reply.type = HEARTBIT;
            reply.id = id;
            reply.value = now;
            if (msgsnd(answers, &reply, sizeof(Reply) - sizeof(long), IPC_NOWAIT) == -1 && errno != EAGAIN) {
                perror("heartbit");
                return 1;
            }
            next = now + interval;
        }

        Request r;
        int flags = 0;
        if (interval > 0)
            flags = IPC_NOWAIT;
        int n = msgrcv(queue, &r, sizeof(Request) - sizeof(long), 0, flags);
        if (n == -1) {
            if (errno == EIDRM || errno == EINVAL)
                return 0;
            if (errno == EINTR)
                continue;
            if (errno != ENOMSG) {
                perror("msgrcv");
                return 1;
            }
            int delay = 5;
            if (next - now < delay)
                delay = next - now;
            if (usleep(delay * 1000) == -1 && errno != EINTR) {
                perror("usleep");
                return 1;
            }
            continue;
        }

        now = now_ms();
        if (r.type == HEARTBIT) {
            interval = r.interval;
            next = now + interval;
            continue;
        }

        reply.id = r.id;
        reply.type = r.type;
        reply.value = 0;
        if (r.depth > 0) {
            if (send_next(&r) == 0)
                continue;
            reply.type = FAILED;
        } else if (r.type == START) {
            if (start == 0)
                start = now;
        } else if (r.type == STOP) {
            if (start != 0) {
                total += now - start;
                start = 0;
            }
        } else if (r.type == TIME) {
            reply.value = total;
            if (start != 0)
                reply.value += now - start;
        }

        if (msgsnd(answers, &reply, sizeof(Reply) - sizeof(long), IPC_NOWAIT) == -1) {
            perror("msgsnd");
            return 1;
        }
    }
}

#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include "network.h"

struct Node {
    int id, parent, pid, queue;
    int pending, missing;
    long long last;
};

static struct Node nodes[MAX_NODES];
static int answers, interval;

int init_tree()
{
    answers = msgget(IPC_PRIVATE, 0600);
    if (answers == -1)
        perror("msgget");
    return answers;
}

int find(int id)
{
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].pid != 0 && nodes[i].id == id)
            return i;
    }
    return -1;
}

int available(int i)
{
    while (i != -1) {
        if (nodes[i].pid <= 0 || nodes[i].missing)
            return 0;
        i = nodes[i].parent;
    }
    return 1;
}

void delete_queue(int q)
{
    if (msgctl(q, IPC_RMID, NULL) == -1 && errno != EINVAL)
        perror("msgctl");
}

void create(int id, int parent)
{
    int p = find(parent);
    if (id == -1 || find(id) != -1) {
        puts("Error: Already exists");
        return;
    }
    if (parent != -1 && p == -1) {
        puts("Error: Parent not found");
        return;
    }
    if (!available(p)) {
        puts("Error: Parent is unavailable");
        return;
    }

    int i = 0;
    while (i < MAX_NODES && nodes[i].pid != 0)
        i++;
    if (i == MAX_NODES) {
        puts("Error: Too many nodes");
        return;
    }

    int q = msgget(IPC_PRIVATE, 0600);
    if (q == -1) {
        perror("msgget");
        puts("Error: Cannot create queue");
        return;
    }
    int pid = fork();
    if (pid == 0) {
        if (signal(SIGTERM, SIG_DFL) == SIG_ERR || signal(SIGINT, SIG_IGN) == SIG_ERR)
            _exit(1);
        _exit(worker(id, q, answers, interval));
    }
    if (pid < 0) {
        perror("fork");
        delete_queue(q);
        puts("Error: Cannot create process");
        return;
    }

    nodes[i].id = id;
    nodes[i].parent = p;
    nodes[i].queue = q;
    nodes[i].pid = pid;
    nodes[i].last = now_ms();
    nodes[i].missing = 0;
    nodes[i].pending = 0;
    printf("Ok: %d\n", pid);
}

void execute(int id, int command)
{
    int i = find(id);
    if (i == -1) {
        printf("Error:%d: Not found\n", id);
        return;
    }
    if (!available(i)) {
        printf("Error:%d: Node is unavailable\n", id);
        return;
    }

    Request r;
    r.type = command;
    r.id = id;
    r.interval = 0;
    r.depth = 0;
    // Записываем путь от получателя к корню
    int j = i;
    while (j != -1) {
        r.path[r.depth] = nodes[j].queue;
        r.depth++;
        j = nodes[j].parent;
    }
    if (send_next(&r) == -1)
        printf("Error:%d: Send failed\n", id);
    else
        nodes[i].pending++;
}

void heartbit(int ms)
{
    interval = ms;
    Request r;
    r.type = HEARTBIT;
    r.interval = ms;
    int error = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].pid == 0)
            continue;
        nodes[i].last = now_ms();
        nodes[i].missing = 0;
        if (nodes[i].pid > 0) {
            r.id = nodes[i].id;
            r.depth = 1;
            r.path[0] = nodes[i].queue;
            if (send_next(&r) == -1)
                error = 1;
        }
    }
    if (error)
        puts("Error: Cannot send heartbit");
    else
        puts("Ok");
}

void read_answers()
{
    Reply a;
    int size = sizeof(Reply) - sizeof(long);
    while (1) {
        int n = msgrcv(answers, &a, size, 0, IPC_NOWAIT);
        if (n == -1) {
            if (errno != ENOMSG && errno != EINTR)
                perror("msgrcv");
            return;
        }
        int i = find(a.id);
        if (i == -1)
            continue;
        if (a.type == HEARTBIT) {
            if (a.pid == nodes[i].pid && a.value >= nodes[i].last) {
                nodes[i].last = a.value;
                nodes[i].missing = 0;
            }
            continue;
        }
        if (nodes[i].pending == 0)
            continue;
        nodes[i].pending--;
        if (a.type == FAILED)
            printf("Error:%d: Send failed\n", a.id);
        else if (a.type == TIME)
            printf("Ok:%d: %lld\n", a.id, a.value);
        else
            printf("Ok:%d\n", a.id);
    }
}

void fail_pending(int i)
{
    while (nodes[i].pending > 0) {
        printf("Error:%d: Node is unavailable\n", nodes[i].id);
        nodes[i].pending--;
    }
}

void check_nodes()
{
    read_answers();
    long long now = now_ms();
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].pid == 0)
            continue;
        if (nodes[i].pid > 0) {
            int pid = waitpid(nodes[i].pid, NULL, WNOHANG);
            if (pid == -1 && errno != EINTR)
                perror("waitpid");
            if (pid > 0) {
                delete_queue(nodes[i].queue);
                nodes[i].pid = -1;
            }
        }
        if (interval > 0 && !nodes[i].missing && now - nodes[i].last >= 4LL * interval) {
            printf("Heartbit: node %d is unavailable now\n", nodes[i].id);
            nodes[i].missing = 1;
        }
    }
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].pending > 0 && !available(i))
            fail_pending(i);
    }
}

int delay_ms()
{
    if (interval > 0 && interval < 10)
        return interval;
    return 10;
}

// Перед изменением дерева собираем ответы на уже отправленные команды
void wait_answers()
{
    long long end = now_ms() + 2000;
    while (now_ms() < end) {
        check_nodes();
        int count = 0;
        for (int i = 0; i < MAX_NODES; i++)
            count += nodes[i].pending;
        if (count == 0)
            return;
        if (usleep(1000) == -1 && errno != EINTR) {
            perror("usleep");
            break;
        }
    }
    for (int i = 0; i < MAX_NODES; i++)
        fail_pending(i);
}

void close_node(int i)
{
    int pid = nodes[i].pid;
    delete_queue(nodes[i].queue);
    if (kill(pid, SIGCONT) == -1 && errno != ESRCH)
        perror("kill");
    int result = waitpid(pid, NULL, 0);
    while (result == -1 && errno == EINTR)
        result = waitpid(pid, NULL, 0);
    if (result == -1)
        perror("waitpid");
    nodes[i].pid = 0;
}

void remove_node(int id)
{
    wait_answers();
    int i = find(id);
    if (i == -1) {
        puts("Error: Not found");
    } else if (!available(i)) {
        puts("Error: Node is unavailable");
    } else {
        close_node(i);
        for (int j = 0; j < MAX_NODES; j++) {
            if (nodes[j].parent == i)
                nodes[j].parent = nodes[i].parent;
        }
        puts("Ok");
    }
}

void finish()
{
    wait_answers();
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].pid > 0)
            close_node(i);
    }
    delete_queue(answers);
}

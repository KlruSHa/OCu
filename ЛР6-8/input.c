#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "network.h"

int number(char *s, int *value)
{
    char *end;
    long n = strtol(s, &end, 10);
    if (*end != 0 || n < INT_MIN || n > INT_MAX)
        return 0;
    *value = n;
    return 1;
}

int command(char *line)
{
    char cmd[16], a[32], b[32], extra;
    int id, parent = -1;
    int n = sscanf(line, "%15s %31s %31s %c", cmd, a, b, &extra);
    if (n < 1)
        return 0;
    if (n == 1 && strcmp(cmd, "exit") == 0)
        return 1;

    if (n < 2 || n > 3 || !number(a, &id)) {
        puts("Error: Invalid command");
    } else if (strcmp(cmd, "create") == 0) {
        if (n == 3 && !number(b, &parent))
            puts("Error: Invalid parent");
        else
            create(id, parent);
    } else if (n == 2 && strcmp(cmd, "remove") == 0) {
        remove_node(id);
    } else if (n == 2 && strcmp(cmd, "heartbit") == 0 && id > 0) {
        heartbit(id);
    } else if (n == 3 && strcmp(cmd, "exec") == 0) {
        if (strcmp(b, "start") == 0)
            execute(id, START);
        else if (strcmp(b, "stop") == 0)
            execute(id, STOP);
        else if (strcmp(b, "time") == 0)
            execute(id, TIME);
        else
            printf("Error:%d: Unknown action\n", id);
    } else {
        puts("Error: Invalid command");
    }
    return 0;
}

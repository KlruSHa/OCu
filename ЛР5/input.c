#include <stdio.h>
#include "input.h"

int read_command(int *a, int *b)
{
    char line[128];
    int cmd;

    char *s = fgets(line, sizeof(line), stdin);
    while (s != NULL) {
        int n = sscanf(line, "%d %d %d", &cmd, a, b);
        if (n == 1 && cmd == 0)
            return 0;
        if (n == 3 && cmd == 1 && *a > 0 && *b > 0)
            return 1;
        if (n == 2 && cmd == 2 && *a > 0)
            return 2;

        printf("Введите 1 A B, 2 K или 0. Числа должны быть натуральными.\n");
        s = fgets(line, sizeof(line), stdin);
    }
    return -1;
}

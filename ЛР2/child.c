#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char *line = NULL;
    size_t size = 0;
    long n = getline(&line, &size, stdin);
    while (n > 0) {
        long len = strcspn(line, "\r\n");
        for (long i = len - 1; i >= 0; i--)
            putchar(line[i]);
        putchar('\n');

        n = getline(&line, &size, stdin);
    }
    free(line);
    return 0;
}

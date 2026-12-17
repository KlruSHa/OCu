#include <stdio.h>
#include "input.h"
#include "mathlib.h"

int main()
{
    int a, b;
    int cmd = read_command(&a, &b);
    while (cmd != -1) {
        if (cmd == 1)
            printf("GCF = %d\n", GCF(a, b));
        else if (cmd == 2)
            printf("Pi = %.7f\n", Pi(a));
        else
            printf("Переключение доступно только в ./dynamic\n");
        cmd = read_command(&a, &b);
    }
    return 0;
}

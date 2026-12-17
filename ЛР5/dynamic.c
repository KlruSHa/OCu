#include <stdio.h>
#include <dlfcn.h>
#include "input.h"

int main()
{
    char *names[] = {"./libfirst.so", "./libsecond.so"};
    int i = 0;
    int a, b;

    while (1) {
        void *lib = dlopen(names[i], RTLD_NOW);
        if (lib == NULL) {
            printf("%s\n", dlerror());
            return 1;
        }

        int (*gcf)(int, int) = dlsym(lib, "GCF");
        float (*pi)(int) = dlsym(lib, "Pi");
        if (gcf == NULL || pi == NULL) {
            printf("В библиотеке нет нужных функций\n");
            dlclose(lib);
            return 1;
        }
        printf("Загружена %s\n", names[i]);

        int cmd = read_command(&a, &b);
        while (cmd > 0) {
            if (cmd == 1)
                printf("GCF = %d\n", gcf(a, b));
            else
                printf("Pi = %.7f\n", pi(a));
            cmd = read_command(&a, &b);
        }

        dlclose(lib);
        if (cmd == -1)
            break;
        // По команде 0 меняем номер библиотеки
        i = 1 - i;
    }
    return 0;
}

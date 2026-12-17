#include "mathlib.h"

int GCF(int a, int b)
{
    int d = a;
    if (b < a)
        d = b;
    while (a % d != 0 || b % d != 0)
        d--;
    return d;
}

float Pi(int k)
{
    double product = 1;
    for (int i = 0; i < k; i++) {
        double x = 2.0 * (i + 1);
        product *= x * x / (x * x - 1);
    }
    return 2 * product;
}

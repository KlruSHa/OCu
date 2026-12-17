#include "mathlib.h"

int GCF(int a, int b)
{
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

float Pi(int k)
{
    double sum = 0;
    int sign = 1;
    for (int i = 0; i < k; i++) {
        sum += sign / (2.0 * i + 1);
        sign = -sign;
    }
    return 4 * sum;
}

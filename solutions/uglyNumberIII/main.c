#include <stdio.h>

static long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        long long t = a; a = b; b = t;
    }
    return a;
}

static long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd(a, b)) * b;
}

/**
 * Conta quantos números até 'mid' são divisíveis por a, b ou c.
 * Usa o Princípio da Inclusão-Exclusão.
 */
static long long countUgly(long long mid, long long a, long long b, long long c,
                           long long ab, long long ac, long long bc, long long abc) {
    return (mid / a) + (mid / b) + (mid / c)
         - (mid / ab) - (mid / ac) - (mid / bc)
         + (mid / abc);
}

int nthUglyNumber(int n, int a, int b, int c) {
    long long ab = lcm(a, b);
    long long ac = lcm(a, c);
    long long bc = lcm(b, c);
    long long abc = lcm(ab, c);

    long long low = 1; 
    long long high = 2000000000000000000LL; 
    if (a < high / n) high = (long long)a * n; // Estimativa mais apertada

    long long ans = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (countUgly(mid, a, b, c, ab, ac, bc, abc) >= n) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return (int)ans;
}
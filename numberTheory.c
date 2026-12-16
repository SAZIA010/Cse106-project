/*
 * numberTheory.c  -  function bodies for numberTheory.h
 * Written by Sazia Binte Mohiuddin, ID 2026-2-60-010
 */
#include "numberTheory.h"

/* Recursive Euclidean algorithm on non-negative values. */
static unsigned long long gcdUnsigned(unsigned long long a, unsigned long long b)
{
    if (b == 0)
        return a;
    return gcdUnsigned(b, a % b);
}

long long GCD(long long a, long long b)
{
    /* take the size of each number without its sign (safe for any value) */
    unsigned long long x = (unsigned long long)a;
    unsigned long long y = (unsigned long long)b;
    if (a < 0) x = 0ULL - x;
    if (b < 0) y = 0ULL - y;
    return (long long)gcdUnsigned(x, y);
}

/* Trial division: 2 first, then odd divisors 3, 5, 7, ... up to sqrt(n). */
bool isPrime(long long n)
{
    if (n < 2)
        return false;
    if (n == 2)
        return true;
    if (n % 2 == 0)
        return false;
    for (long long i = 3; i <= n / i; i += 2)
        if (n % i == 0)
            return false;
    return true;
}

/* nPr = (n-r+1) * (n-r+2) * ... * n. The biggest result, 20!, fits. */
long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > 20)
        return -1;
    if (r > n)
        return 0;
    long long answer = 1;
    for (int k = n - r + 1; k <= n; k++)
        answer *= k;
    return answer;
}

/*
 * Pascal's triangle: C(i, j) = C(i-1, j-1) + C(i-1, j).
 * The table for 0..60 is filled once, the first time nCr is called.
 * Only additions are used, and no entry is larger than C(60, 30),
 * so nothing overflows.
 */
long long nCr(int n, int r)
{
    static long long pascal[61][61];
    static bool ready = false;

    if (n < 0 || r < 0 || n > 60)
        return -1;
    if (r > n)
        return 0;

    if (!ready) {
        for (int i = 0; i <= 60; i++) {
            pascal[i][0] = 1;
            pascal[i][i] = 1;
            for (int j = 1; j < i; j++)
                pascal[i][j] = pascal[i - 1][j - 1] + pascal[i - 1][j];
        }
        ready = true;
    }
    return pascal[n][r];
}

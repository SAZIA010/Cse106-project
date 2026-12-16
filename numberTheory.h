/*
 * numberTheory.h  -  number theory helper library (CSE106)
 * Written by Sazia Binte Mohiuddin, ID 2026-2-60-010
 */
#ifndef NUMBERTHEORY_H_INCLUDED
#define NUMBERTHEORY_H_INCLUDED

#include <stdbool.h>

/* GCD: greatest common divisor of a and b (Euclidean algorithm).
 *   a, b    : numbers with 0 <= a, b <= 10^18
 *   returns : gcd(a, b); GCD(0, 0) = 0
 *   note    : a negative argument is used without its sign            */
long long GCD(long long a, long long b);

/* isPrime: checks whether n is a prime number.
 *   n       : number with 0 <= n <= 10^12
 *   returns : true if n is prime, false otherwise (false for all n < 2) */
bool isPrime(long long n);

/* nPr: number of ordered arrangements of r items out of n.
 *   n, r    : 0 <= r <= n <= 20
 *   returns : n!/(n-r)!, 0 if r > n, -1 if n or r < 0 or n > 20        */
long long nPr(int n, int r);

/* nCr: number of ways to choose r items out of n (order ignored).
 *   n, r    : 0 <= r <= n <= 60
 *   returns : n!/(r!(n-r)!), 0 if r > n, -1 if n or r < 0 or n > 60    */
long long nCr(int n, int r);

#endif

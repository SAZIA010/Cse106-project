/*
 * main.c  -  test program for numberTheory and graphTheory
 * Written by Sazia Binte Mohiuddin, ID 2026-2-60-010
 *
 * Compile: gcc -Wall main.c numberTheory.c graphTheory.c -o cse106
 * Run    : ./cse106        -> every test
 *          ./cse106 3      -> only test part 3 (parts 1 to 8)
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

/* one number-theory test case: what is called, the answer we expect,
 * and the answer the library gives */
typedef struct {
    const char *call;
    long long expected;
    long long output;
} TestCase;

static void runTable(const char *title, TestCase t[], int count)
{
    int ok = 0;
    printf("=== %s ===\n", title);
    printf("%-26s | %-20s | %-20s | %s\n", "Call", "Expected", "Output", "Result");
    printf("---------------------------+----------------------"
           "+----------------------+-------\n");
    for (int i = 0; i < count; i++) {
        int same = (t[i].expected == t[i].output);
        ok += same;
        printf("%-26s | %-20lld | %-20lld | %s\n", t[i].call,
               t[i].expected, t[i].output, same ? "OK" : "WRONG");
    }
    printf("%d of %d correct\n\n", ok, count);
}

/* ---------------- Part 1 to 4: numberTheory ---------------- */

static void part1GCD(void)
{
    TestCase t[] = {
        {"GCD(56, 98)",          14, GCD(56, 98)},
        {"GCD(13, 0)",           13, GCD(13, 0)},
        {"GCD(0, 0)",             0, GCD(0, 0)},
        {"GCD(10^18, 10^18-4)",   4,
                 GCD(1000000000000000000LL, 999999999999999996LL)},
        {"GCD(10^18-1, 10^18-3)", 1, GCD(999999999999999999LL, 999999999999999997LL)},
    };
    runTable("Part 1: GCD", t, 5);
}

static void part2Prime(void)
{
    /* isPrime returns bool; stored as 1 (true) or 0 (false) */
    TestCase t[] = {
        {"isPrime(0)",            0, isPrime(0)},
        {"isPrime(1)",            0, isPrime(1)},
        {"isPrime(29)",           1, isPrime(29)},
        {"isPrime(21)",           0, isPrime(21)},
        {"isPrime(999999999961)", 1, isPrime(999999999961LL)},
        {"isPrime(999999999999)", 0, isPrime(999999999999LL)},
        {"isPrime(-11)",          0, isPrime(-11)},
    };
    runTable("Part 2: isPrime (1 = true, 0 = false)", t, 7);
}

static void part3nPr(void)
{
    TestCase t[] = {
        {"nPr(7, 0)",                1, nPr(7, 0)},
        {"nPr(6, 2)",               30, nPr(6, 2)},
        {"nPr(20, 20)", 2432902008176640000LL, nPr(20, 20)},
        {"nPr(2, 3)   r > n",        0, nPr(2, 3)},
        {"nPr(22, 1)  n > 20",      -1, nPr(22, 1)},
        {"nPr(4, -2)  negative",    -1, nPr(4, -2)},
    };
    runTable("Part 3: nPr", t, 6);
}

static void part4nCr(void)
{
    TestCase t[] = {
        {"nCr(9, 0)",                1, nCr(9, 0)},
        {"nCr(9, 9)",                1, nCr(9, 9)},
        {"nCr(8, 3)",               56, nCr(8, 3)},
        {"nCr(60, 30)", 118264581564861424LL, nCr(60, 30)},
        {"nCr(3, 4)   r > n",        0, nCr(3, 4)},
        {"nCr(62, 5)  n > 60",      -1, nCr(62, 5)},
        {"nCr(-3, 2)  negative",    -1, nCr(-3, 2)},
    };
    runTable("Part 4: nCr", t, 7);
}

/* ---------------- Part 5 to 8: graphTheory ---------------- */

static void freeRows(int **a, int rows)
{
    if (a == NULL) return;
    for (int i = 0; i < rows; i++)
        free(a[i]);
    free(a);
}

static void part5EdgeList(void)
{
    int N = 5, E = 4;
    printf("=== Part 5: createGraph(%d, %d) edge list ===\n", N, E);
    int **g = createGraph(N, E);
    if (g == NULL) {
        printf("createGraph returned NULL\n");
        return;
    }
    for (int i = 0; i < E; i++)
        printf("edge %d : (%d, %d)\n", i + 1, g[i][0], g[i][1]);
    freeRows(g, E);
    printf("\n");
}

/* builds a matrix, prints it, prints degrees, then checks the totals */
static void matrixTest(int N, int E, int Directed, int round)
{
    printf("--- Round %d: %s, N = %d, E = %d ---\n",
           round, Directed ? "directed" : "undirected", N, E);
    int **adj = createAdjacencyMatrix(N, E, Directed);
    if (adj == NULL) {
        printf("createAdjacencyMatrix returned NULL\n");
        return;
    }
    for (int u = 0; u < N; u++) {
        printf("   ");
        for (int v = 0; v < N; v++)
            printf("%d ", adj[u][v]);
        printf("\n");
    }
    printDegree(N, adj, Directed);

    int total = 0;                          /* number of 1s in the matrix */
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++)
            total += adj[u][v];
    if (Directed)
        printf("Total in-degree = total out-degree = %d, E = %d  =>  %s\n\n",
               total, E, total == E ? "matches" : "does NOT match");
    else
        printf("Sum of degrees = %d, 2E = %d  =>  %s\n\n",
               total, 2 * E, total == 2 * E ? "matches" : "does NOT match");
    freeRows(adj, N);
}

static void part6Undirected(void)
{
    printf("=== Part 6: undirected adjacency matrix ===\n");
    matrixTest(5, 6, 0, 1);
    matrixTest(5, 6, 0, 2);
}

static void part7Directed(void)
{
    printf("=== Part 7: directed adjacency matrix ===\n");
    matrixTest(5, 6, 1, 1);
    matrixTest(5, 6, 1, 2);
}

static void part8Invalid(void)
{
    printf("=== Part 8: invalid input ===\n");
    int **a = createGraph(5, 15);
    printf("createGraph(5, 15)               : %s\n", a == NULL ? "NULL" : "array");
    int **b = createAdjacencyMatrix(5, 25, 1);
    printf("createAdjacencyMatrix(5, 25, 1)  : %s\n", b == NULL ? "NULL" : "array");
    int **c = createGraph(0, 0);
    printf("createGraph(0, 0)                : %s\n", c == NULL ? "NULL" : "array");
    int **d = createAdjacencyMatrix(4, 2, 3);
    printf("createAdjacencyMatrix(4, 2, 3)   : %s\n", d == NULL ? "NULL" : "array");
    printf("printDegree(4, NULL, 1)          : ");
    printDegree(4, NULL, 1);
    printf("printDegree(0, NULL, 0)          : ");
    printDegree(0, NULL, 0);
    printf("\n");
}

int main(int argc, char *argv[])
{
    srand((unsigned) time(NULL));           /* seed once, before any graph */

    printf("Sazia Binte Mohiuddin  -  ID: 2026-2-60-010  -  CSE106 Section 12\n\n");

    int part = (argc > 1) ? atoi(argv[1]) : 0;     /* 0 means run everything */
    if (part == 0 || part == 1) part1GCD();
    if (part == 0 || part == 2) part2Prime();
    if (part == 0 || part == 3) part3nPr();
    if (part == 0 || part == 4) part4nCr();
    if (part == 0 || part == 5) part5EdgeList();
    if (part == 0 || part == 6) part6Undirected();
    if (part == 0 || part == 7) part7Directed();
    if (part == 0 || part == 8) part8Invalid();
    return 0;
}

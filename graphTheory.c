/*
 * graphTheory.c  -  function bodies for graphTheory.h
 * Written by Sazia Binte Mohiuddin, ID 2026-2-60-010
 */
#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>

/* Frees an array made by newTable. Safe if the array is NULL. */
static void freeTable(int **table, int rows)
{
    if (table == NULL)
        return;
    for (int i = 0; i < rows; i++)
        free(table[i]);
    free(table);
}

/* Makes a rows x cols table of zeros: one malloc for the row pointers
 * and one calloc per row. Returns NULL (and frees everything) on failure. */
static int **newTable(int rows, int cols)
{
    int **table = malloc((rows > 0 ? rows : 1) * sizeof(int *));
    if (table == NULL)
        return NULL;
    for (int i = 0; i < rows; i++) {
        table[i] = calloc(cols, sizeof(int));
        if (table[i] == NULL) {
            freeTable(table, i);
            return NULL;
        }
    }
    return table;
}

/* Random node number from 0 to N-1. */
static int randomNode(int N)
{
    return rand() % N;
}

/* Largest number of edges allowed for N nodes. */
static int edgeLimit(int N, int Directed)
{
    if (Directed)
        return N * (N - 1);
    return N * (N - 1) / 2;
}

int **createGraph(int N, int E)
{
    if (N < 1 || N > 100 || E < 0 || E > edgeLimit(N, 0))
        return NULL;

    int **edges = newTable(E, 2);
    int **used = newTable(N, N);            /* used[u][v] = 1 once u-v is taken */
    if (edges == NULL || used == NULL) {
        freeTable(edges, E);
        freeTable(used, N);
        return NULL;
    }

    int count = 0;
    while (count < E) {
        int u = randomNode(N);
        int v = randomNode(N);
        if (u == v || used[u][v])           /* self-loop or repeated edge */
            continue;                       /* -> try another pair        */
        used[u][v] = used[v][u] = 1;        /* u-v and v-u are the same edge */
        edges[count][0] = u;
        edges[count][1] = v;
        count++;
    }

    freeTable(used, N);
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (N < 1 || N > 100 || (Directed != 0 && Directed != 1))
        return NULL;
    if (E < 0 || E > edgeLimit(N, Directed))
        return NULL;

    int **matrix = newTable(N, N);
    if (matrix == NULL)
        return NULL;

    int count = 0;
    while (count < E) {
        int u = randomNode(N);
        int v = randomNode(N);
        if (u == v || matrix[u][v] == 1)    /* self-loop or repeated edge */
            continue;
        matrix[u][v] = 1;
        if (!Directed)
            matrix[v][u] = 1;               /* undirected: keep it symmetric */
        count++;
    }
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (N < 1 || N > 100) {
        printf("Error: invalid number of nodes (%d). N must be 1 to 100.\n", N);
        return;
    }
    if (Directed != 0 && Directed != 1) {
        printf("Error: Directed must be 0 or 1, not %d.\n", Directed);
        return;
    }
    if (adjMatrix == NULL) {
        printf("Error: the adjacency matrix is NULL.\n");
        return;
    }
    for (int i = 0; i < N; i++) {
        if (adjMatrix[i] == NULL) {
            printf("Error: row %d of the adjacency matrix is NULL.\n", i);
            return;
        }
    }

    for (int node = 0; node < N; node++) {
        int outDeg = 0, inDeg = 0;
        for (int k = 0; k < N; k++) {
            outDeg += adjMatrix[node][k];   /* row: edges leaving node    */
            inDeg  += adjMatrix[k][node];   /* column: edges entering node */
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", node, inDeg, outDeg);
        else
            printf("Node %d: degree = %d\n", node, outDeg);
    }
}

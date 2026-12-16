/*
 * graphTheory.h  -  random graph library (CSE106)
 * Written by Sazia Binte Mohiuddin, ID 2026-2-60-010
 *
 * Nodes are 0 .. N-1. Edges are random, with no self-loops and no
 * repeated edges.
 *
 * MEMORY: every returned 2D array is an array of row pointers, and each
 * row is allocated separately. Free it like this:
 *     for (int i = 0; i < rows; i++) free(arr[i]);
 *     free(arr);
 * (rows = E for createGraph, rows = N for createAdjacencyMatrix)
 *
 * RANDOM SEED: this library does NOT call srand(). Call
 *     srand((unsigned) time(NULL));
 * once at the start of main, before the first graph is created.
 */
#ifndef GRAPHTHEORY_H_INCLUDED
#define GRAPHTHEORY_H_INCLUDED

/* createGraph: random undirected graph stored as an edge list.
 *   N       : number of nodes, 1 <= N <= 100
 *   E       : number of edges, 0 <= E <= N(N-1)/2
 *   returns : E x 2 array, row i = the two end nodes of edge i;
 *             NULL if N or E is out of range                            */
int **createGraph(int N, int E);

/* createAdjacencyMatrix: random graph stored as an adjacency matrix.
 *   N        : number of nodes, 1 <= N <= 100
 *   E        : number of edges, 0 <= E <= N(N-1)/2 (undirected)
 *                                or 0 <= E <= N(N-1) (directed)
 *   Directed : 1 = directed graph, 0 = undirected graph
 *   returns  : N x N array, [u][v] = 1 if there is an edge u -> v, else 0;
 *              NULL if any input is out of range                        */
int **createAdjacencyMatrix(int N, int E, int Directed);

/* printDegree: prints the degree of every node, one line per node.
 *   N         : number of nodes, 1 <= N <= 100
 *   adjMatrix : N x N adjacency matrix
 *   Directed  : 1 = print in-degree and out-degree, 0 = print degree
 *   returns   : nothing; prints an error message for invalid input      */
void printDegree(int N, int **adjMatrix, int Directed);

#endif

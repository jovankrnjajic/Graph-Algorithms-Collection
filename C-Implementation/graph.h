#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdbool.h>

typedef struct adjNode {
    int vertex, weight;
    struct adjNode *next;
} adjNode;

typedef enum { WHITE, GRAY, BLACK } Color;

typedef struct {
    int id, parent, dist, start;
    Color color;
    adjNode *adj;
} gNode;

typedef struct {
    int src, dest, weight;
} Edge;

typedef struct {
    int V, E;
    gNode *vertices;        // lista susedstva sa podacima za bfs
    Edge *edges;            // lista grana za Bellman-Ford
    adjNode **input_adj;    // lista ulaznih grana zbog prim-a
} Graph;

Graph inicializeGraph(int v, int e);
void addEdge(int u, int v, int w, Graph *g, int i);
bool deleteEdge(Graph *g, int u, int v);
Graph loadGraph(FILE *file);
void resetColor(Graph *g);
void freeGraph(Graph *g);
void ispisiCvor(gNode *vertex);

#endif
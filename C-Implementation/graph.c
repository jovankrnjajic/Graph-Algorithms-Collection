#include "graph.h"
#include <stdlib.h>

Graph inicializeGraph(int v, int e) {
    Graph g;
    g.E = e;
    g.V = v;
    
    g.vertices = malloc(sizeof(gNode) * v);
    g.input_adj = malloc(sizeof(adjNode*) * v);  
    g.edges = malloc(sizeof(Edge) * e);
    
    if (!g.vertices || !g.input_adj || !g.edges) exit(1);
    
    for (int i = 0; i < v; i++) {
        g.vertices[i].color = WHITE;
        g.vertices[i].dist = -1;
        g.vertices[i].adj = NULL;      
        g.input_adj[i] = NULL;         
        g.vertices[i].id = i;
        g.vertices[i].parent = -1;
        g.vertices[i].start = -1;
    }
    
    for (int i = 0; i < e; i++) {
        g.edges[i].dest = -1;
        g.edges[i].src = -1;
        g.edges[i].weight = 0;
    }
    
    return g;
}

void addEdge(int u, int v, int w, Graph *g, int i) {
    adjNode *newNodeOut = malloc(sizeof(adjNode));
    if (!newNodeOut) exit(1);
    newNodeOut->vertex = v;
    newNodeOut->weight = w;
    newNodeOut->next = g->vertices[u].adj;
    g->vertices[u].adj = newNodeOut;
    
    // ista usmerena grana se upisuje i u obrnutom smeru u odvojenoj listi
    adjNode *newNodeIn = malloc(sizeof(adjNode));
    if (!newNodeIn) exit(1);
    newNodeIn->vertex = u;    
    newNodeIn->weight = w;
    newNodeIn->next = g->input_adj[v]; 
    g->input_adj[v] = newNodeIn;

    g->edges[i].src = u;
    g->edges[i].dest = v;
    g->edges[i].weight = w;
}

// kada korisnik obrise granu, samo stavim da ona ide na -1
bool deleteEdge(Graph *g, int u, int v) {
    for (int i = 0; i < g->E; i++) {
        if (g->edges[i].src == u && g->edges[i].dest == v) {
            g->edges[i].dest = -1;
            return true;
        }
    }
    return false;
}

Graph loadGraph(FILE *file) {
    int v, e, u, w, i = 0;
    fscanf(file, "%d %d", &v, &e);
    Graph g = inicializeGraph(v, e);
    while (fscanf(file, "%d %d %d", &u, &v, &w) == 3)
        addEdge(u, v, w, &g, i++);
    return g;
}

void resetColor(Graph *g) {
    for (int i = 0; i < g->V; i++)
        g->vertices[i].color = WHITE;
}

void freeGraph(Graph *g) {
    for (int i = 0; i < g->V; i++) {
        // izlazne grane (iz vertices[i].adj)
        while (g->vertices[i].adj) {
            adjNode *temp = g->vertices[i].adj;
            g->vertices[i].adj = g->vertices[i].adj->next;
            free(temp);
        }
        // ulazne grane (iz input_adj[i])
        while (g->input_adj[i]) {
            adjNode *temp = g->input_adj[i];
            g->input_adj[i] = g->input_adj[i]->next;
            free(temp);
        }
    }
    free(g->vertices);
    free(g->input_adj);
    free(g->edges);
}

void ispisiCvor(gNode *vertex) {
    printf("\t%d\t%d\t\t%d\t\t%d\n", vertex->id, vertex->parent, vertex->start, vertex->dist);
}
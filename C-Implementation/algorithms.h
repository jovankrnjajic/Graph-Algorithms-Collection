#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <stdio.h>
#include <stdbool.h>
#include "graph.h"
#include "ds.h"

void bfs(Graph *g);
void Bellman_Ford(Graph *g, int start);
void MSTprint(Graph *g, FILE *izlaz);

#endif
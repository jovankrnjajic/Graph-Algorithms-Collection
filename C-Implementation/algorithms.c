#include "algorithms.h"
#include <stdlib.h>
#include <limits.h>

static void bfs_from(Graph *g, int s) {
    queue q = inicialize_queue();
    enqueue(&q, s);
    g->vertices[s].color = GRAY;
    while (q.front) {
        int u = dequeue(&q);
        g->vertices[u].color = BLACK;
        int dist_u = g->vertices[u].dist;
        for (adjNode *temp = g->vertices[u].adj; temp; temp = temp->next) {
            int v = temp->vertex;
            if (g->vertices[v].color == WHITE) {
                g->vertices[v].color = GRAY;
                g->vertices[v].parent = u;
                g->vertices[v].dist = dist_u + 1;
                g->vertices[v].start = s;
                enqueue(&q, v);
            }
        }
        ispisiCvor(&g->vertices[u]);
    }  
}

void bfs(Graph *g) {
    // pokrivaju se i cvorovi koji su izolovani
    for (int i = 0; i < g->V; i++)
        if (g->vertices[i].color == WHITE) {
            g->vertices[i].dist = 0;
            g->vertices[i].start = i;
            bfs_from(g, i);
        }
}

static void relax(int dist[], Edge *edge) {
    int v = edge->dest, u = edge->src, w = edge->weight;
    if (v == -1) return;
    if (dist[u] == INT_MAX) return;
    if (dist[v] > dist[u] + w)
        dist[v] = dist[u] + w;
}

static void print_dist(int dist[], int V) {
    for (int i = 0; i<V; i++) {
        if (dist[i] == INT_MAX) 
            printf("\tCvor: %d, +\u221E\n", i);
        else if (dist[i] == INT_MIN)
            printf("\tCvor: %d, -\u221E\n", i);
        else 
            printf("\tCvor: %d, %d\n", i, dist[i]);
    }
}

void Bellman_Ford(Graph *g, int start) {
    int V = g->V, E = g->E;
    int dist[V];
    for (int i = 0; i<V; i++)
        dist[i] = INT_MAX;
    dist[start] = 0;
    for (int i = 0; i < V-1; i++)
        for (int j = 0; j < E; j++) {
            if (g->edges[j].dest == -1) continue;
            relax(dist, &g->edges[j]);
        }
    // provera postojanja negativnog ciklusa
    for (int j = 0; j < E; j++) {
        if (g->edges[j].dest == -1) continue;
        
        int u = g->edges[j].src;
        int v = g->edges[j].dest;
        int w = g->edges[j].weight;
        
        if (dist[u] != INT_MAX && dist[v] > dist[u] + w)
            dist[v] = INT_MIN;
    }
    print_dist(dist, V);
}

static void processAdjList(adjNode *list, int u, minHeap *ipq, bool visited[], int parent[]) {
    for (adjNode *temp = list; temp; temp = temp->next) {
        int v = temp->vertex;
        int w = temp->weight;
        
        // preskacemo vec posecen cvor
        if (visited[v]) continue;
        
        // ako se cvor nalazi u minHeap-u proveravamo da li je trenutno stanje povoljnije
        if (!contains(ipq, v)) {
            insert(ipq, w, v);
            parent[v] = u;
        } else if (w < getKey(ipq, v)) {
            decreaseKey(ipq, v, w);
            parent[v] = u;
        }
    }
}

// da bi primov algoritam radio potreban je usmeren graf, 
// tako da su za svaku granu dodate i one u suprotnom smeru 
// u odvojenu listu koja se koristi samo za prim
static bool prim(Graph *g, int parent[]) {
    int V = g->V;
    int count = 0;
    bool visited[V];
    for (int i = 0; i < V; i++)
        visited[i] = false;
    minHeap ipq = inicialize_minHeap();

    visited[0] = true;
    count = 1;
    parent[0] = -1; 
 
    // imam dve liste, za ulazne i izlazne grane, tj tretiram graf kao usmeren
    processAdjList(g->vertices[0].adj, 0, &ipq, visited, parent);  
    processAdjList(g->input_adj[0], 0, &ipq, visited, parent);
    
    while (ipq.size != 0 && count < V) {
        HeapNode edge = extractMin(&ipq);
        int u = edge.id;
        
        if (!visited[u]) {
            visited[u] = true;
            count++;

            processAdjList(g->vertices[u].adj, u, &ipq, visited, parent);  
            processAdjList(g->input_adj[u], u, &ipq, visited, parent);
        }
    }
    // ukoliko count ne odgovara broju cvorova MST nema odgovarajucu formu
    destroy_minHeap(&ipq);
    return count == V;
}

void MSTprint(Graph *g, FILE *izlaz) {
    int V = g->V;
    int mst_arr[V];
    // na pocetku svaki cvor za prethodnika ima -1
    for (int i = 0; i<V; i++)
        mst_arr[i] = -1;
    bool test = prim(g, mst_arr);
    if (test) 
        for (int i = 0; i<V; i++)
            fprintf(izlaz, "%d %d\n", i, mst_arr[i]);
    else 
        fprintf(izlaz, "Ne postoji MST za ovaj graf.\n");
}
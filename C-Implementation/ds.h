#ifndef DS_H
#define DS_H

#include <stdbool.h>

typedef struct node {
    int val;
    struct node *next;
} qNode;

typedef struct {
    qNode *front;
    qNode *tail;
} queue;

queue inicialize_queue();
void enqueue(queue *q, int value);
int dequeue(queue *q);

typedef struct {
    int id, key;
} HeapNode;

typedef struct {
    HeapNode *arr;
    int *indexMap;
    int cap, size;
} minHeap;

minHeap inicialize_minHeap();
void insert(minHeap *h, int key, int id);
HeapNode extractMin(minHeap *h);
bool contains(minHeap *h, int id);
void decreaseKey(minHeap *h, int id, int newKey);
int getKey(minHeap *h, int id);
void destroy_minHeap(minHeap *h);

#endif
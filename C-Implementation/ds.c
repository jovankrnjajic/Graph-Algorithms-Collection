#include "ds.h"
#include <stdlib.h>
#include <limits.h>

queue inicialize_queue() {
    queue q;
    q.front = NULL;
    q.tail = NULL;
    return q;
}

void enqueue(queue *q, int value) {
    qNode *newNode = malloc(sizeof(qNode));
    if (!newNode) exit(1);
    newNode->val = value;
    newNode->next = NULL;
    if (!q->front) {
        q->front = newNode;
        q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

int dequeue(queue *q) {
    if (!q || !q->front) return -1;
    qNode *temp = q->front;
    if (q->tail == q->front)
        q->tail = NULL;
    int value = temp->val;
    q->front = temp->next;
    temp->next = NULL;
    free(temp);
    return value;
}

minHeap inicialize_minHeap() {
    minHeap heap;
    heap.size = 0;
    heap.cap = 10;

    heap.arr = malloc(heap.cap * sizeof(HeapNode));    
    heap.indexMap = malloc(heap.cap * sizeof(int));
    if (!heap.arr || !heap.indexMap) exit(1);

    for (int i = 0; i < heap.cap; i++)
        heap.indexMap[i] = -1;
    return heap;
}

static void swap(minHeap *h, int i, int j) {
    HeapNode temp = h->arr[i];
    h->arr[i] = h->arr[j];
    h->arr[j] = temp;
    
    h->indexMap[h->arr[i].id] = i;
    h->indexMap[h->arr[j].id] = j;
}

static void heapify_up(minHeap *h, int i) {
    while (i > 0) {
        int parent = (i-1)/2;
        if (h->arr[parent].key > h->arr[i].key)
            swap(h, parent, i);
        else break;
        i = parent;
    }
}

static void heapify_down(minHeap *h, int i) {
    int n = h->size;
    while (i < n / 2) {
        int smallest = i, l = 2*i + 1, r = 2*i + 2;
        if (l<n && h->arr[l].key < h->arr[smallest].key)
            smallest = l;
        if (r<n && h->arr[r].key < h->arr[smallest].key)
            smallest = r;
        if (smallest != i) {
            swap(h, smallest, i);
            i = smallest;
        } else
            break;
    }
}

void insert(minHeap *h, int key, int id) {
    if (id >= h->cap) {
        int newCap = h->cap * 2;
        HeapNode *temp = realloc(h->arr, newCap * sizeof(HeapNode));
        if (!temp) exit(1);
        h->arr = temp;
        int *tmp = realloc(h->indexMap, newCap * sizeof(int));
        if (!tmp) exit(1);
        h->indexMap = tmp;
        for (int i = h->cap; i < newCap; i++)
            h->indexMap[i] = -1;
        h->cap = newCap;
    }
    h->arr[h->size].id = id;
    h->arr[h->size].key = key;
    h->indexMap[id] = h->size;

    heapify_up(h, h->size);
    h->size++;
}

HeapNode extractMin(minHeap *h) {
    if (h->size == 0) {
        HeapNode empty = {-1, -1};
        return empty;
    }
    HeapNode min = h->arr[0];
    h->indexMap[min.id] = -1;
    h->size--;
    swap(h, 0, h->size);
    heapify_down(h, 0);
    return min;
}

bool contains(minHeap *h, int id) {
    return (id >= 0 && id < h->cap && h->indexMap[id] != -1);
}

void decreaseKey(minHeap *h, int id, int newKey) {
    if (!contains(h, id)) return;

    int pos = h->indexMap[id];

    if (newKey >= h->arr[pos].key) return;

    h->arr[pos].key = newKey;
    heapify_up(h, pos);
}

int getKey(minHeap *h, int id) {
    return (contains(h, id))? h->arr[h->indexMap[id]].key: INT_MAX;
}

void destroy_minHeap(minHeap *h) {
    free(h->arr); 
    free(h->indexMap);  
    h->arr = NULL;   
    h->size = h->cap = 0;
}
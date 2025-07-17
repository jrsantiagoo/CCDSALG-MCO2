#include "main.h"

typedef struct 
{
    int nodes[MAX_NODES + 1];
    int head,
        tail;
    int nodesCount;
} queue;

void create(queue *Q);
int isFull(queue Q);
int isEmpty(queue Q);
void enqueue(queue *Q, int x);
int dequeue(queue *Q);
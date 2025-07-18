#ifndef QUEUE_H
#define QUEUE_H
#include "main.h"

/*  The struct that represents a queue of nodes.
    @param nodes the array of nodes
    @param head the start of the queue
    @param tail the end of the queue
    @param nodesCount the number of nodes currently in the queue
*/
typedef struct 
{
    int nodes[MAX_NODES + 1],
        head,
        tail,
        nodesCount;
} queue;

void create(queue *Q);
int isFull(queue Q);
int isEmpty(queue Q);
void enqueue(queue *Q, int x);
int dequeue(queue *Q);

#endif
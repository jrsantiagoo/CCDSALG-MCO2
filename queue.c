#include "queue.h"

void create(queue *Q)
{
    Q->head = 0;
    Q->tail = 0;
    Q->nodesCount = 0;
}

int isFull(queue Q)
{
    return Q.nodesCount >= MAX_NODES;
}

int isEmpty(queue Q)
{
    return Q.nodesCount <= 0;
}

void enqueue(queue *Q, int x)
{
    if(!isFull(*Q))
    {
        Q->nodes[Q->tail] = x;
        Q->nodesCount++;
        if(Q->tail < MAX_NODES)
            Q->tail++;
        else
            Q->tail = 0;
    }
    else
        printf("Overflow Error\n");
}

int dequeue(queue *Q)
{
    int temp = -1;
    if(!isEmpty(*Q))
    {
        temp = Q->nodes[Q->head];
        Q->nodesCount--;
        if(Q->head < MAX_NODES)
            Q->head++;
        else
            Q->head = 0;
    }
    else
        printf("Underflow Error\n");
    
    return temp;
}

//for testing only
void printQueue(queue Q)
{
    int i, h = Q.head;

    printf("Count: %d\n", Q.nodesCount);
    for(i = 0; i < Q.nodesCount; i++)
    {
        printf("%d ", Q.nodes[h]);
        if(h < MAX_NODES)
            h++;
        else
            h = 0;
    }
    printf("\n");
    printf("Head: %d\n", Q.head);
    printf("Tail: %d\n", Q.tail);
}
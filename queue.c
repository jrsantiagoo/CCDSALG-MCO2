#include "queue.h"

/*  Initializes the values of an empty queue.
    @param Q the address of the queue to be created
    @param return void
*/
void create(queue *Q)
{
    Q->head = 0;
    Q->tail = 0;
    Q->nodesCount = 0;
}

/*  Checks if a queue is full.
    @param Q the queue to be checked
    @return 1 if the queue is full or 0 if otherwise
*/
int isFull(queue Q)
{
    return Q.nodesCount >= MAX_NODES;
}

/*  Checks if a queue is empty.
    @param Q the queue to be checked
    @return 1 if the queue is empty or 0 if otherwise
*/
int isEmpty(queue Q)
{
    return Q.nodesCount <= 0;
}

/*  Adds an element to the end of the queue.
    @param Q the address of the queue
    @param x the element to be added
    @return void
*/
void enqueue(queue *Q, 
             int   x)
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

/*  Removes an element from the start of the queue.
    @param Q the address of the queue
    @return the element that was dequeued
*/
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
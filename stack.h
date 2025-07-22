#ifndef STACK_H
#define STACK_H
#include "main.h"

/*  The struct that represents a stack of points
    on a Cartesian Plane.
    @param points The array of points
    @param top The index of the element at the top of the stack
    @param nextToTop The index of the element second from the top of the stack
*/
typedef struct 
{
    int nodes[MAX_NODES + 1],
        top;
} stack;

void createStack(stack *st);
void push(stack *st, int node);
int isStackFull(stack *st);
int isStackEmpty(stack *st);
int pop(stack *st);
int top(stack *st);
#endif
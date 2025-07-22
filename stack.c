#include "stack.h"
#include <stdio.h>

/*  Creates a stack and initializes
    its top and nextToTop values to
    -1 and -2 respectively.
    @param st The address of the stack to be created
    @return void
*/
void createStack(stack *st)
{
    st->top = -1;
}

/*  Checks if a stack is full.
    @param st The address of the stack
    @return 0 if the stack is not full, 1 if the stack is full
*/
int isStackFull(stack *st)
{
    return st->top >= MAX_NODES-1;
}

/*  Checks if a stack is empty.
    @param st The address of the stack
    @return 0 if the stack is not empty, 1 if the stack is empty
*/
int isStackEmpty(stack *st)
{
    return st->top <= -1;
}

/*  Adds an element to the top of the stack.
    @param st The address of the stack
    @param point The point to be added
    @return void
*/
void push(stack *st, int node)
{
    if (isStackFull(st))
        printf("Overflow error\n");
    else
    {
        st->top++;
        st->nodes[st->top] = node;
    }
}

/*  Removes an element from the top of the stack.
    @param st The address of the stack
    @return The point popped
*/
int pop(stack *st)
{
    int temp = 0;

    if (isStackEmpty(st))
    {
        printf("Underflow error\n");
        return temp;
    } 
    else 
    {
        int temp = st->nodes[st->top]; 
        st->top--;
        return temp;
    }

}

/*  Gets the top element of the stack.
    @param st The address of the stack
    @return The point at the top of the stack
*/
int top(stack *st)
{
    return st->nodes[st->top];
}

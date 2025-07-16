#ifndef MAIN_H
#define MAIN_H
#define MAX_NAMES 20  

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef char Str8[9];
typedef char Str20[21];

typedef struct nodeTag Node;  // forward declaration

struct nodeTag 
{
    Str8 name;
    Node *neighbors;
};

typedef struct
{
    int matrix[MAX_NAMES][MAX_NAMES];
    Str8 name[MAX_NAMES];
    int nameCount;
} AdjacencyMatrix;

#endif
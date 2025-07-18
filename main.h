#ifndef MAIN_H
#define MAIN_H
#define MAX_NODES 20  

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef char Str8[9]; //for node names
typedef char Str20[21]; //for filenames

/*  The struct that represents a node in an Adjacency List.
    @param name the name of the node
    @param neighbors the pointer to the nodes neigbors
*/
typedef struct nodeTag 
{
    Str8 name;
    struct nodeTag *neighbors;
} Node;

/*  The struct that represents the Adjacency Matrix representation of a graph.
    @param matrix the 2d matrix that tells if the two nodes are adjacent or not
                  wherein its indices correspond to indices of the array of node names
    @param names the array of node names
    @param nodeCount the number of nodes
*/
typedef struct
{
    int     matrix[MAX_NODES][MAX_NODES];
    Str8    names[MAX_NODES];
    int     nodeCount;
} AdjacencyMatrix;

#endif
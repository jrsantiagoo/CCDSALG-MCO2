#ifndef BONUS_H
#define BONUS_H
#include "main.h"

/*  The struct that represents an edge.
    @param nodeA the node on one end of the edge
    @param nodeB the node on the other end of the edge
*/
typedef struct
{
    Str8 nodeA,
         nodeB;
} Edge;

/*  The struct that represents an edge list.
    @param edges the array of edges
    @param edgesCount the number of edges
*/
typedef struct
{
    Edge edges[(MAX_NODES * (MAX_NODES - 1))/2]; //formula for maximum number of edges
    int  edgesCount;
} EdgeList;

int searchEdge(EdgeList eList, Edge key);
void sortEdgeNodes(Edge *e);
void sortEdges(EdgeList *eList);
void BuildEdgeList(Node AdjList[], EdgeList *eList, int nodeCount);
#endif
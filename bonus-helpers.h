#ifndef BONUS_H
#define BONUS_H
#include "main.h"

typedef struct
{
    Str8 nodeA,
         nodeB;
} Edge;

typedef struct
{
    Edge edges[(MAX_NODES * (MAX_NODES - 1))/2];
    int  edgesCount;
} EdgeList;

int searchEdge(EdgeList eList, Edge key);
void sortEdgeNodes(Edge *e);
void sortEdges(EdgeList *eList);
void BuildEdgeList(Node AdjList[], EdgeList *eList, int nodeCount);
#endif
#ifndef BONUS_C
#define BONUS_C
#include "bonus-helpers.h"

int searchEdge(EdgeList eList, 
               Edge     key)
{
    int i = 0, found = 0;

    while(i < eList.edgesCount && !found)
    {
        if((strcmp(eList.edges[i].nodeA, key.nodeA) == 0 &&
            strcmp(eList.edges[i].nodeB, key.nodeB) == 0) ||
           (strcmp(eList.edges[i].nodeB, key.nodeA) == 0 &&
            strcmp(eList.edges[i].nodeA, key.nodeB) == 0))
            found = 1;
        else
            i++;
    }

    if(found)
        return i;
    else
        return -1;
}

void sortEdgeNodes(Edge *e)
{
    Str8 temp;
    if(strcmp(e->nodeA, e->nodeB) > 0)
    {
        strcpy(temp, e->nodeA);
        strcpy(e->nodeA, e->nodeB);
        strcpy(e->nodeB, temp);
    }
}

void sortEdges(EdgeList *eList)
{
    int   i, 
          j,
          min;
    Edge  temp;

    for(i = 0; i < eList->edgesCount; i++)
    {
        sortEdgeNodes(&eList->edges[i]);
    }

    for(i = 0; i < eList->edgesCount - 1; i++)
    {
        min = i;
        for(j = i + 1; j < eList->edgesCount; j++)
        {
            if(strcmp(eList->edges[j].nodeA, eList->edges[min].nodeA) < 0 ||
              (strcmp(eList->edges[j].nodeA, eList->edges[min].nodeA) == 0 &&
               strcmp(eList->edges[j].nodeB, eList->edges[min].nodeB) < 0))
                min = j;
        }
        if(min != i)
        {
            temp = eList->edges[i],
            eList->edges[i] = eList->edges[min];
            eList->edges[min] = temp;
        }
    }
}

void BuildEdgeList(Node     AdjList[], 
                   EdgeList *eList, 
                   int      nodeCount)
{
    int  i;
    Edge temp;
    Node *curr;

    eList->edgesCount = 0;

    for(i = 0; i < nodeCount; i++)
    {
        curr = AdjList[i].neighbors;
        while(curr)
        {
            strcpy(temp.nodeA, AdjList[i].name);
            strcpy(temp.nodeB, curr->name);
            if(searchEdge(*eList, temp) == -1)
            {
                eList->edges[eList->edgesCount] = temp;
                eList->edgesCount++;
            }
            curr = curr->neighbors;
        }
    }

    sortEdges(eList);
}

#endif
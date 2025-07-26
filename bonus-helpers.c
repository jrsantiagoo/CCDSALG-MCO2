#ifndef BONUS_C
#define BONUS_C
#include "bonus-helpers.h"

/*  Searches for an edge in an edge list.
    @param eList the edge list to be searched
    @param key the edge being searched for
    @return the index of the edge if found, or -1 if not found
*/
int searchEdge(EdgeList eList, 
               Edge     key)
{
    int i = 0, found = 0;

    while(i < eList.edgesCount && !found)
    {   //compare both arrangements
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

/*  Places the node with the lower ID in as the first node in the edge.
    @param e the address of the egde
    @return void
*/
void sortEdgeNodes(Edge *e)
{
    Str8 temp;
    if(strcmp(e->nodeA, e->nodeB) > 0)
    {   //swap position of nodes
        strcpy(temp, e->nodeA);
        strcpy(e->nodeA, e->nodeB);
        strcpy(e->nodeB, temp);
    }
}

/*  Sorts an edge list.
    @param the edge list to be sorted
    @return void
*/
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
        {   //compare first nodes
            if(strcmp(eList->edges[j].nodeA, eList->edges[min].nodeA) < 0 ||
            //compare second nodes if first nodes are equal
              (strcmp(eList->edges[j].nodeA, eList->edges[min].nodeA) == 0 &&
               strcmp(eList->edges[j].nodeB, eList->edges[min].nodeB) < 0))
                min = j;
        }
        if(min != i)
        {   //swap if needed
            temp = eList->edges[i],
            eList->edges[i] = eList->edges[min];
            eList->edges[min] = temp;
        }
    }
}

/*  Converts an adjacency list into an edge list.
    @param AdjList the adjacency list
    @param eList the address of the edge list to be built
    @param nodeCount the number of nodes in the adjacency list
    @return void
*/
void BuildEdgeList(Node     AdjList[], 
                   EdgeList *eList, 
                   int      nodeCount)
{
    int  i;
    Edge temp;
    Node *curr;

    eList->edgesCount = 0;

    for(i = 0; i < nodeCount; i++)
    {   //get first neighbor of the node
        curr = AdjList[i].neighbors;
        while(curr)
        {   //copy to a temporary edge first
            strcpy(temp.nodeA, AdjList[i].name);
            strcpy(temp.nodeB, curr->name);

            //check if temp exists in the edge list before adding
            if(searchEdge(*eList, temp) == -1)
            {
                eList->edges[eList->edgesCount] = temp;
                eList->edgesCount++;
            }
            curr = curr->neighbors; //get next neighbor
        }
    }

    sortEdges(eList);
}

#endif
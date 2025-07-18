#include "main.h"
#include "traversal.h"
#include "queue.c"
#include "main_helpers.c"

void BFS(AdjacencyMatrix AdjMatrix, char startNode[])
{
    int     isVisited[MAX_NODES],
            visitedCount = 0,
            i, 
            nameIdx;
    queue   main,
            temp,
            final;

    //set status of all nodes to unvisited
    for(i = 0; i < AdjMatrix.nodeCount; i++)
        isVisited[i] = 0;
    
    create(&main);
    create(&temp);
    create(&final);

    nameIdx = searchName(AdjMatrix.names, startNode, AdjMatrix.nodeCount);
    enqueue(&main, nameIdx);

    printQueue(main);
}
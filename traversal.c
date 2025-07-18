#include "main.h"
#include "traversal.h"
#include "queue.c"
#include "main_helpers.c"

void visitNode(queue *Q, int isVisited[], int idx)
{
    isVisited[idx] = 1;
    enqueue(Q, idx);
}

void sortQueue(queue *Q, char nodeNames[][9])
{
    Str8 namesToSort[MAX_NODES],
         tempName;
    int i, j, min, tempNum;

    printf("\n");
    for(i = 0; i < Q->nodesCount; i++)
    {   
        printf("%d-%s ", Q->nodes[i], nodeNames[Q->nodes[i]]);
        strcpy(namesToSort[i], nodeNames[Q->nodes[i]]);
    }

    for(i = 0; i < Q->nodesCount - 1; i++)
    {
        min = i;
        for(j = i + 1; j < Q->nodesCount; j++)
        {
            if(strcmp(namesToSort[j], namesToSort[min]) < 0)
                min = j;
        }

        if(min != i)
        {
            strcpy(tempName, namesToSort[i]);
            strcpy(namesToSort[i], namesToSort[min]);
            strcpy(namesToSort[min], tempName);
            
            tempNum = Q->nodes[i];
            Q->nodes[i] = Q->nodes[min];
            Q->nodes[min] = tempNum;            
        }
    }

    printf("\n");
    for(i = 0; i < Q->nodesCount; i++)
        printf("%s ", namesToSort[i]);
    printf("\n");
}

queue BFS(AdjacencyMatrix AdjMatrix, char startNode[])
{
    int     isVisited[MAX_NODES],
            i, 
            nameIdx;
    queue   mainQ,
            tempQ,
            finalQ;

    //set status of all nodes to unvisited
    for(i = 0; i < AdjMatrix.nodeCount; i++)
        isVisited[i] = 0;
    
    create(&mainQ);
    create(&tempQ);
    create(&finalQ);

    nameIdx = searchName(AdjMatrix.names, startNode, AdjMatrix.nodeCount);
    enqueue(&mainQ, nameIdx);
    int x = 1;
    while(!isEmpty(mainQ))
    {        
        nameIdx = dequeue(&mainQ);
        if(!isVisited[nameIdx])
        {
            visitNode(&finalQ, isVisited, nameIdx);
            printf("\nIteration: %d\n", x);//debug
            for(i = 0; i < AdjMatrix.nodeCount; i++)
            {
                if(AdjMatrix.matrix[nameIdx][i] == 1 && !isVisited[i])
                {
                    enqueue(&tempQ, i);
                    printf("%d ", i);
                }
            }
            x++; //debug
            sortQueue(&tempQ, AdjMatrix.names);
            while(!isEmpty(tempQ))
                enqueue(&mainQ, dequeue(&tempQ));
        }
    }

    return finalQ;
}
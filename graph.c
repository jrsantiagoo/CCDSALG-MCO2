#include "graph.h"
#include "main_helpers.c"

void BuildMatrix(Node AdjList[], AdjacencyMatrix *AdjMatrix, int nodeCount)
{
    int i, j, colIdx;
    Node *current;

    AdjMatrix->nodeCount = nodeCount;
    for(i = 0; i < nodeCount; i++)
    {
        strcpy(AdjMatrix->names[i], AdjList[i].name);
    }

    for(i = 0; i < nodeCount; i++)
    {
        for(j = 0; j < nodeCount; j++)
        {
            AdjMatrix->matrix[i][j] = 0;
        }
        
        current = AdjList[i].neighbors;
        do
        {
            if(current != NULL)
            {
                colIdx = searchName(AdjMatrix->names, current->name, nodeCount);
                AdjMatrix->matrix[i][colIdx] = 1;
                current = current->neighbors;
            }
        } while(current != NULL); 
    }
}
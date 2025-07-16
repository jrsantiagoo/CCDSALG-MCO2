#include <stdio.h>
#include "main.h"
#include "import.c"
#include "graph.c"

void printGraph(Node AdjList[], int count) {
    for (int i = 0; i < count; i++) 
    {
        printf("%s", AdjList[i].name);
        Node *curr = AdjList[i].neighbors;
        while (curr) 
        {
            printf(" -> %s", curr->name);
            curr = curr->neighbors;
        }
        printf("\n");
    }
}

void printMatrix(AdjacencyMatrix AdjMatrix)
{
    int i, j;

    printf("\nADJACENCY MATRIX:\n");
    printf("Count: %d\n", AdjMatrix.nodeCount);
    for(i = 0; i < AdjMatrix.nodeCount; i++)
    {
        printf("%s ", AdjMatrix.names[i]);
    }
    printf("\n");

    for(i = 0; i < AdjMatrix.nodeCount; i++)
    {
        for(j = 0; j < AdjMatrix.nodeCount; j++)
        {
            printf("%d ", AdjMatrix.matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Node AdjList[20];
    AdjacencyMatrix AdjMatrix;
    int nodeCount = 0;
    Str20 fileName;

    printf("Input filename: ");
    scanf("%s", fileName);

    if(ReadInputFile(fileName, AdjList, &nodeCount))
    {   
        printGraph(AdjList, nodeCount);
        BuildMatrix(AdjList, &AdjMatrix, nodeCount);
        printMatrix(AdjMatrix);
    }

    return 0;
}

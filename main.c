#include <stdio.h>
#include <string.h>
#include "main.h"
#include "import.c"
#include "graph.c"
#include "output_file1.c"
#include "output_file2.c"
#include "output_file3.c"
#include "output_file4.c"
#include "output_file5.c"
#include "output_file6.c"

void printGraph(Node AdjList[], int count) {
    int i;
    for (i = 0; i < count; i++) 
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

    printf("%-9s", " ");
    for(i = 0; i < AdjMatrix.nodeCount; i++)
    {
        printf("%-9s", AdjMatrix.names[i]);
    }
    printf("\n");

    for(i = 0; i < AdjMatrix.nodeCount; i++)
    {
        printf("%-9s", AdjMatrix.names[i]);
        for(j = 0; j < AdjMatrix.nodeCount; j++)
        {
            printf("%-9d", AdjMatrix.matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Node AdjList[MAX_NODES];
    AdjacencyMatrix AdjMatrix;
    int nodeCount = 0;
    Str20 inputFilename;
    Str20 graphName;
    Str8 sortedNames[MAX_NODES];

    printf("Input filename: ");
    scanf("%s", inputFilename);

    if(ReadInputFile(inputFilename, AdjList, &nodeCount))
    {  
        getGraphName(inputFilename, graphName);
        printGraph(AdjList, nodeCount);
        BuildMatrix(AdjList, &AdjMatrix, nodeCount);
        printMatrix(AdjMatrix);
        sortNames(sortedNames, AdjMatrix.names, nodeCount);

        ProduceOutputFile2(strcat(graphName, "-DEGREE.TXT"), AdjMatrix, sortedNames);
        getGraphName(inputFilename, graphName);

        ProduceOutputFile3(strcat(graphName, "-LIST.TXT"), AdjList, nodeCount);
        getGraphName(inputFilename, graphName);
        
        ProduceOutputFile4(strcat(graphName, "-MATRIX.TXT"), AdjMatrix);
        getGraphName(inputFilename, graphName);
    }

    return 0;
}

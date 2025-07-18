#include "main.h"
#include "import.c"
#include "graph.c"
#include "traversal.c"

int main() {
    
    Node AdjList[MAX_NODES];
    AdjacencyMatrix AdjMatrix;
    int nodeCount = 0;
    Str20 inputFilename;
    Str8 startName;
    Str8 sortedNames[MAX_NODES];

    printf("Input filename: ");
    scanf("%s", inputFilename);

    if(ReadInputFile(inputFilename, AdjList, &nodeCount))
    {  
        BuildMatrix(AdjList, &AdjMatrix, nodeCount);

        printf("Start Node: ");
        scanf("%s", startName);
        queue Q = BFS(AdjMatrix, startName);

        printf("\nBFS Traversal:\n");
        for(int i = 0; i < nodeCount; i++)
        {
            printf("%s ", AdjMatrix.names[dequeue(&Q)]);
        }
    }
    return 0;
}
#include "main.h"
#include "import.c"
#include "graph.c"
#include "traversal.c"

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
        BuildMatrix(AdjList, &AdjMatrix, nodeCount);

        BFS(AdjMatrix, "Hal");
    }

    return 0;
}
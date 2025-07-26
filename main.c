#include "main.h"
#include "import.c"
#include "graph.c"
#include "output_file1.c"
#include "output_file2.c"
#include "output_file3.c"
#include "output_file4.c"
#include "output_file5.c"
#include "output_file6.c"

//to be removed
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

//to be removed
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
    Node            AdjList[MAX_NODES];
    AdjacencyMatrix AdjMatrix;
    int             nodeCount = 0;
    Str20           inputFilename,
                    outputFilename,
                    graphName; //stored as a string for concatenation
    Str8            startNode, //ID of the start node for the traversals
                    sortedNames[MAX_NODES];

    printf("Input filename: ");
    scanf(" %s", inputFilename);

    if(ReadInputFile(inputFilename, AdjList, &nodeCount))
    {  
        printGraph(AdjList, nodeCount); // to be removed
        BuildMatrix(AdjList, &AdjMatrix, nodeCount);
        printMatrix(AdjMatrix); // to be removed
        sortNames(sortedNames, AdjMatrix.names, nodeCount);

        getGraphName(inputFilename, graphName);
        
        ProduceOutputFile1(strcat(strcpy(outputFilename, graphName), "-SET.TXT"), AdjList, AdjMatrix, nodeCount, sortedNames, graphName);

        ProduceOutputFile2(strcat(strcpy(outputFilename, graphName), "-DEGREE.TXT"), AdjMatrix, sortedNames);

        ProduceOutputFile3(strcat(strcpy(outputFilename, graphName), "-LIST.TXT"), AdjList, nodeCount);
        
        ProduceOutputFile4(strcat(strcpy(outputFilename, graphName), "-MATRIX.TXT"), AdjMatrix);

        printf("Input start vertex for the traversal: ");
        scanf(" %s", startNode);
        if(searchName(sortedNames, startNode, nodeCount) != -1)
        {
            ProduceOutputFile5(strcat(strcpy(outputFilename, graphName), "-BFS.TXT"), AdjMatrix, startNode);

            ProduceOutputFile6(strcat(strcpy(outputFilename, graphName), "-DFS.TXT"), AdjMatrix, startNode, sortedNames);
        }
        else
            printf("Vertex %s not found.", startNode);
    }
    else
        printf("File %s not found.\n", inputFilename);
    
    return 0;
}

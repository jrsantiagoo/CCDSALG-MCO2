#include "main.h"
#include "bonus-helpers.c"
#include "import.c"
#include "graph.c"
#include "output_file7.c"

void printEdgeList(EdgeList eList)
{
    int i; 

    for(i = 0; i < eList.edgesCount; i++)
    {
        printf("(%s,%s)", eList.edges[i].nodeA, eList.edges[i].nodeB);
        if(i < eList.edgesCount - 1)
            printf(",");
        
    }
    printf("\n");
}

int main() {
    Node            AdjListMain[MAX_NODES],
                    AdjListSub[MAX_NODES];
    AdjacencyMatrix AdjMatrixMain,
                    AdjMatrixSub;
    EdgeList        eListMain,
                    eListSub;
    int             nodeCountMain = 0,
                    nodeCountSub = 0;
    Str20           inputFilename,
                    outputFilename,
                    graphNameMain,
                    graphNameSub; //stored as a string for concatenation
    Str8            sortedNamesMain[MAX_NODES],
                    sortedNamesSub[MAX_NODES];

    printf("Input filename of main graph: ");
    scanf(" %s", inputFilename);

    if(ReadInputFile(inputFilename, AdjListMain, &nodeCountMain))
    {
        getGraphName(inputFilename, graphNameMain);

        printf("Input filename of subgraph: ");
        scanf(" %s", inputFilename);
        if(ReadInputFile(inputFilename, AdjListSub, &nodeCountSub))
        {
            getGraphName(inputFilename, graphNameSub);
            BuildMatrix(AdjListMain, &AdjMatrixMain, nodeCountMain);
            BuildMatrix(AdjListSub, &AdjMatrixSub, nodeCountSub);
            sortNames(sortedNamesMain, AdjMatrixMain.names, nodeCountMain);
            sortNames(sortedNamesSub, AdjMatrixSub.names, nodeCountSub);

            BuildEdgeList(AdjListMain, &eListMain, nodeCountMain);
            BuildEdgeList(AdjListSub, &eListSub, nodeCountSub);

            printEdgeList(eListMain);
            printEdgeList(eListSub);

            strcpy(outputFilename, graphNameMain);
            strcat(outputFilename, "-");
            strcat(outputFilename, graphNameSub);
            strcat(outputFilename, "-SUBGRAPH.TXT");
            
            ProduceOutputFile7(outputFilename, eListMain, eListSub, graphNameMain, graphNameSub, sortedNamesMain, sortedNamesSub, nodeCountMain, nodeCountSub);
        }
        else
        {
            printf("File %s not found.\n", inputFilename);
        }
    }
    else
        printf("File %s not found.\n", inputFilename);
    
    return 0;
}
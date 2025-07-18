#include "output_file5.h"
#include "traversal.c"

void ProduceOutputFile5(char outputFilename[], AdjacencyMatrix AdjMatrix, char startNode[])
{
    FILE *fp;
    queue BFSsequence = BFS(AdjMatrix, startNode);

    fp = fopen(outputFilename, "wt");
    if(fp != NULL)
    {
        while(!isEmpty(BFSsequence))
        {
            fprintf(fp, "%s ", AdjMatrix.names[dequeue(&BFSsequence)]);
        }
        fclose(fp);
    }
}
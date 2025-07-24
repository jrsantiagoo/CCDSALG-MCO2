#include "output_file6.h"
#include "traversal_DFS.c"

/*  Writes the Breadth First Search sequence of a graph given a start node to a file.
    @param outputFilename the name of the output file and extension
    @param AdjMatrix the Adjacency Matrix
    @param startNode the name of the start node
    @return void
*/
void ProduceOutputFile6(char            outputFilename[], 
                        AdjacencyMatrix AdjMatrix, 
                        char            startNode[])
{
    FILE  *fp;
    stack DFSsequence = DFS(AdjMatrix, startNode);

    fp = fopen(outputFilename, "wt");
    if(fp != NULL)
    {
        while(!isStackEmpty(&DFSsequence)){
            fprintf(fp, "%s ", AdjMatrix.names[pop(&DFSsequence)]);
        }
        fclose(fp);
    }
}
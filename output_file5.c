/*  Programmer: Santiago
    Code Tester: Ponce, Santiago, Sy
*/

#include "output_file5.h"
#include "traversal_BFS.c"

/*  Writes the Breadth First Search sequence of a graph given a start node to a file.
    @param outputFilename the name of the output file and extension
    @param AdjMatrix the Adjacency Matrix
    @param startNode the name of the start node
    @return void
*/
void ProduceOutputFile5(char            outputFilename[], 
                        AdjacencyMatrix AdjMatrix, 
                        char            startNode[])
{
    FILE  *fp;
    queue BFSsequence = BFS(AdjMatrix, startNode);

    fp = fopen(outputFilename, "wt");
    if(fp != NULL)
    {
        while(!isQueueEmpty(BFSsequence))
            fprintf(fp, "%s ", AdjMatrix.names[dequeue(&BFSsequence)]);
        
        fclose(fp);
    }
}
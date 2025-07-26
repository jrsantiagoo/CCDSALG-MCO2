/*  Programmer: Ponce
    Code Tester: Ponce, Santiago, Sy
*/

#include "output_file6.h"
#include "traversal_DFS.c"

/*  Writes the Depth First Search sequence of a graph given a start node to a file.
    @param outputFilename the name of the output file and extension
    @param AdjMatrix the Adjacency Matrix
    @param startNode the name of the start node
    @param sortedNames sorted array of names
    @return void
*/
void ProduceOutputFile6(char            outputFilename[], 
                        AdjacencyMatrix AdjMatrix, 
                        char            startNode[],
                        Str8 sortedNames[])
{
    FILE  *fp;
    stack DFSsequence = DFS(AdjMatrix, startNode, sortedNames);

    fp = fopen(outputFilename, "wt");
    if(fp != NULL)
    {
        while(!isStackEmpty(&DFSsequence))
        {
            fprintf(fp, "%s ", AdjMatrix.names[pop(&DFSsequence)]);
        }
        fclose(fp);
    }
}
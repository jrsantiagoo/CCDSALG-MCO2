/*  Programmer: Santiago
    Code Tester: Ponce, Santiago, Sy
*/

#include "output_file4.h"

/*  Writes an Adjacency Matrix representation of a graph to a file.
    @param outputFilename the name of the output file and extension
    @param AdjMatrix the Adjacency Matrix
    @return void
*/
void ProduceOutputFile4(char            outputFilename[], 
                        AdjacencyMatrix AdjMatrix)
{
    FILE    *fp;
    int     i, 
            j;

    fp = fopen(outputFilename, "wt");
    if(fp != NULL)
    {
        fprintf(fp, "%-9s", " ");
        //write names on top row
        for(i = 0; i < AdjMatrix.nodeCount; i++)
            fprintf(fp, "%-9s", AdjMatrix.names[i]);

        fprintf(fp, "\n");

        for(i = 0; i < AdjMatrix.nodeCount; i++)
        {   //write name on column
            fprintf(fp, "%-9s", AdjMatrix.names[i]);
            //write adjacency to each node
            for(j = 0; j < AdjMatrix.nodeCount; j++)
                fprintf(fp, "%-9d", AdjMatrix.matrix[i][j]);

            fprintf(fp, "\n");
        }
        fclose(fp);
    }
}
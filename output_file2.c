/*  Programmer: Sy
    Code Tester: Ponce, Santiago, Sy
*/

#include "output_file2.h"

/*  Writes the degree of each node to a file.
    @param outputFilename the name of the output file and extension
    @param AdjMatrix the Adjacency Matrix
    @param sortedNames the sorted array of names
    @return void
*/
void ProduceOutputFile2(char            outputFilename[], 
                        AdjacencyMatrix AdjMatrix, 
                        Str8            sortedNames[])
{
    FILE    *fp;
    int     i, 
            j,
            k, 
            count;
    fp = fopen(outputFilename, "wt");
    if (fp != NULL) 
    {
        for (i = 0; i < AdjMatrix.nodeCount; i++) 
        {
            count = 0;
            for (j = 0; j < AdjMatrix.nodeCount; j++) 
            {
                if (strcmp(sortedNames[i], AdjMatrix.names[j]) == 0)
                {
                    for (k = 0; k < AdjMatrix.nodeCount; k++) 
                    {
                        count += AdjMatrix.matrix[j][k];  // sum of row k
                    }
                    break;
                }
            }
            fprintf(fp, "%-9s%d\n", sortedNames[i], count);
        }
        fclose(fp);
    }
}
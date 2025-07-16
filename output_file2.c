#include "output_file2.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

void ProduceOutputFile2(char *outputFilename, AdjacencyMatrix AdjMatrix, Str8 sortedNames[])
{
    FILE    *fp;
    int     i, 
            j,
            k,
            l;
    fp = fopen(outputFilename, "wt");
    if (fp != NULL) 
    {
        for (i = 0; i < AdjMatrix.nodeCount; i++) 
        {
            int     count = 0;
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
            fprintf(fp, "%s    %d\n", sortedNames[i], count);
        }
    }
}
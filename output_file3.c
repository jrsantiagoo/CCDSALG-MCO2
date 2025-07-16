#include "output_file3.h"
#include <stdio.h>
#include <string.h>

void ProduceOutputFile3(char *outputFilename, Node AdjList[], int count)
{
    FILE    *fp;
    int     i;

    fp = fopen(outputFilename, "wt");
    if (fp != NULL) 
    {
        for (i = 0; i < count; i++) 
        {
            fprintf(fp, "%s", AdjList[i].name);
            Node *curr = AdjList[i].neighbors;
            while (curr) 
            {
                fprintf(fp, "->%s", curr->name);
                curr = curr->neighbors;
            }
            fprintf(fp, "->\\");
            fprintf(fp, "\n");
        }
    }
}
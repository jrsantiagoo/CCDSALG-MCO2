/*  Programmer: Sy
    Code Tester: Ponce, Santiago, Sy
*/

#include "output_file3.h"

/*  Writes the Adjacency List representation of a given graph to a file.
    @param outputFilename the name of the output file and extension
    @param AdjList the Adjacency List
    @param count the number of nodes
    @return void
*/
void ProduceOutputFile3(char  outputFilename[], 
                        Node  AdjList[], 
                        int   count)
{
    FILE    *fp;
    int     i;

    fp = fopen(outputFilename, "wt");
    if (fp != NULL) 
    {
        for (i = 0; i < count; i++) 
        {   //write node names
            fprintf(fp, "%s", AdjList[i].name);
            Node *curr = AdjList[i].neighbors;
            while (curr) 
            {   //write neighbors
                fprintf(fp, "->%s", curr->name);
                curr = curr->neighbors;
            }
            fprintf(fp, "->\\"); //null
            fprintf(fp, "\n");
        }
        fclose(fp);
    }
}
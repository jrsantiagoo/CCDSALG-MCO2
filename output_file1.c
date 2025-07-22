#include "output_file1.h"
#include "main_helpers.c"

/*  Writes the vertices and edges of a given graph.
    @param outputFilename: the name of the output file and extension
    @param AdjList: the Adjacency List
    @param count: the number of nodes
    @param sortedNames: the sorted array of names
    @param graphName: the name of the graph
    @return void
*/
void ProduceOutputFile1(char  outputFilename[], 
                        Node  AdjList[], 
                        AdjacencyMatrix AdjMatrix,
                        int   count,
                        Str8 sortedNames[],
                        Str20 graphName){
    FILE    *fp;
    int     i, j, nCount;
    Str8    low, high, unsortedNeighbors[MAX_NODES], sortedNeighbors[MAX_NODES];

    fp = fopen(outputFilename, "wt");
    if (fp != NULL) 
    {

        //writes the vertices of the graph
        fprintf(fp, "V(%s)={", graphName);
        for (i = 0; i < count-1; i++) 
        {   //write node names except last one
            fprintf(fp, "%s,", sortedNames[i]);
        }
        fprintf(fp, "%s}\n", sortedNames[count-1]);
        
        //writes edges
        fprintf(fp, "E(%s)={", graphName);
        for (i = 0; i < count; i++) 
        {   //write node names
            nCount = 0;
            strcpy(low, sortedNames[i]);
            Node *curr = AdjList[searchName(AdjMatrix.names,low,count)].neighbors;
            while (curr) 
            {   //compare if low is less than high name. If yes, print (low, high)
                strcpy(unsortedNeighbors[nCount], curr->name);
                nCount++;
                curr = curr->neighbors;
            }
            sortNames(sortedNeighbors,unsortedNeighbors,nCount);
            for (j = 0; j < nCount; j++){
                strcpy(high, sortedNeighbors[j]);
                if (strcmp(low, high) < 0){
                    fprintf(fp, "(%s,%s)", low, high);
                    fprintf(fp, ",");
                }
            }
        }
        fseek(fp, -1, SEEK_CUR); //goes back a character to remove the last comma
        fprintf(fp, "}");
        fclose(fp);
    }
}
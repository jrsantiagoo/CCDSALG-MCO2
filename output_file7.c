/*  Programmer: Santiago
    Code Tester: Ponce, Santiago, Sy
*/

#include "output_file7.h"
#include "main_helpers.c"
#include "bonus-helpers.c"

/*  Writes whether or not a graph is a subgraph of 
    another graph with corresponding information.
    @param outputFilename the filename of the output and extension
    @param eListMain the Edge List of the main graph
    @param eListSub the Edge List of the sub graph
    @param graphNameMain the name of the main graph
    @param graphNameSub the name of the sub graph
    @param sortedNamesMain the sorted array of names in the main graph
    @param sortedNamesSub the sorted array of names in the subgraph
    @param nodesCountMain the number of nodes in the main graph
    @param nodesCountSub the number of nodes in the sub graph
    @return void
*/
void ProduceOutputFile7(char      outputFilename[], 
                        EdgeList  eListMain,
                        EdgeList  eListSub,
                        char      graphNameMain[],
                        char      graphNameSub[],
                        char      sortedNamesMain[][9],
                        char      sortedNamesSub[][9],
                        int       nodesCountMain,
                        int       nodesCountSub)
{
    FILE  *fp;
    int   i,
          isSubgraph = 1; //assume given subgraph is a subgraph of the main subgraph

    fp = fopen(outputFilename, "wt");
    if(fp != NULL)
    {
        for(i = 0; i < nodesCountSub; i++)
        {   //write node names in sorted order
            fprintf(fp, "%s ", sortedNamesSub[i]);

            //check if node is in the main graph
            if(searchName(sortedNamesMain, sortedNamesSub[i], nodesCountMain) != -1)
            {
                fprintf(fp, "+\n");
            }
            else
            {
                fprintf(fp, "-\n");
                //automatically not a sub graph if at least one node is not found in the main graph
                isSubgraph = 0;
            }
        }
        for(i = 0; i < eListSub.edgesCount; i++)
        {   //write edges in sorted order
            fprintf(fp, "(%s,%s) ", eListSub.edges[i].nodeA, eListSub.edges[i].nodeB);

            //check if edge is in the main graph
            if(searchEdge(eListMain, eListSub.edges[i]) != -1)
            {
                fprintf(fp, "+\n");
            }
            else
            {
                fprintf(fp, "-\n");
                //automatically not a sub graph if at least one edge is not found in the main graph
                isSubgraph = 0;
            }
        }
        if(isSubgraph)
        {
            fprintf(fp, "%s is a subgraph of %s.", graphNameSub, graphNameMain);
        }
        else
        {
            fprintf(fp, "%s is not a subgraph of %s.", graphNameSub, graphNameMain);
        }
        
        fclose(fp);
    }
}
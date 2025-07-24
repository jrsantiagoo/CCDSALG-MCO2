#include "output_file7.h"
#include "main_helpers.c"
#include "bonus-helpers.c"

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
        {
            fprintf(fp, "%s ", sortedNamesSub[i]);
            if(searchName(sortedNamesMain, sortedNamesSub[i], nodesCountMain) != -1)
            {
                fprintf(fp, "+\n");
            }
            else
            {
                fprintf(fp, "-\n");
                isSubgraph = 0;
            }
        }
        for(i = 0; i < eListSub.edgesCount; i++)
        {
            fprintf(fp, "(%s,%s) ", eListSub.edges[i].nodeA, eListSub.edges[i].nodeB);
            if(searchEdge(eListMain, eListSub.edges[i]) != -1)
            {
                fprintf(fp, "+\n");
            }
            else
            {
                fprintf(fp, "-\n");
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
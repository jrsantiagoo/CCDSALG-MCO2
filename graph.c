/*  Programmer: Ponce, Santiago, Sy
    Code Tester: Ponce, Santiago, Sy
*/

#include "graph.h"
#include "main_helpers.c"

/*  Builds an Adjacency Matrix out of a given Adjacency List.
    @param AdjList the Adjacency List
    @param AdjList the address of the Adjacency Matrix
    @param nodeCount the number of nodes
    @return void
*/
void BuildMatrix(Node            AdjList[], 
                 AdjacencyMatrix *AdjMatrix, 
                 int             nodeCount)
{
    int     i, 
            j, 
            colIdx;
    Node    *current;

    //assign node count and list of names
    AdjMatrix->nodeCount = nodeCount;
    for(i = 0; i < nodeCount; i++)
    {
        strcpy(AdjMatrix->names[i], AdjList[i].name);
    }

    for(i = 0; i < nodeCount; i++)
    {
        //initialize elements in the current row to 0
        for(j = 0; j < nodeCount; j++)
        {
            AdjMatrix->matrix[i][j] = 0;
        }
        
        //get first neighbor of the current node
        current = AdjList[i].neighbors;
        do
        {
            if(current != NULL)
            { //assign 1 if the node is adjacent to the node
                colIdx = searchName(AdjMatrix->names, current->name, nodeCount);
                if(colIdx != -1)
                    AdjMatrix->matrix[i][colIdx] = 1;
                //get next neighbor
                current = current->neighbors;
            }
        } while(current != NULL); 
    }
}
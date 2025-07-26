/*  Programmer: Ponce
    Code Tester: Ponce, Santiago, Sy
*/

#include "traversal_DFS.h"
#include "stack.c"
#include "main_helpers.c"


/*  Visits a node, then traverses through its neighbours on a graph through DFS
    @param AdjMatrix the Adjacency Matrix representation of the graph
    @param MainSt the stack where the nodes in the sequence are added
    @param isVisited used as a checker for whether a given node has been visited or not 
    @param startNode the name of the start node
    @returns void
*/
void traverseDFS(AdjacencyMatrix  AdjMatrix, 
                 stack            *mainSt, 
                 int              isVisited[], 
                 int              nodeIndex,
                 char             sortedNames[][9])
{
    int i;
    for (i = 0; i < AdjMatrix.nodeCount; i++ )
    { 
        int neighborInd;
        neighborInd = searchName(AdjMatrix.names, sortedNames[i], AdjMatrix.nodeCount);           //gets the neighbor in sorted names
        if (AdjMatrix.matrix[nodeIndex][neighborInd] == 1 && isVisited[neighborInd] != 1 ) //checks each neighbor of a node if it has been visited
        {               
            isVisited[neighborInd] = 1;
            push(mainSt, neighborInd);
            traverseDFS(AdjMatrix, mainSt, isVisited, neighborInd, sortedNames); //visits the node then traverses through its neighbors
        }
    }
}

/*  Facilitates a Depth First Search on a graph given a start node.
    @param AdjMatrix: the Adjacency Matrix representation of the graph
    @param startNode: the name of the start node
    @return the stack containing the DFS sequence
*/
stack DFS(AdjacencyMatrix AdjMatrix, 
          char            startNode[], 
          char            sortedNames[][9]){

    int     isVisited[MAX_NODES], //checker for if the node was already visited
            i, 
            nameIdx; //index of names in the array of names in the Adjacency Matrix
    stack   mainSt,
            finalSt; //main stack to be used for the BFS
            
    //set status of all nodes to unvisited
    for(i = 0; i < AdjMatrix.nodeCount; i++)
        isVisited[i] = 0;
    
    //initialize needed stacks
    createStack(&mainSt);
    createStack(&finalSt);

    nameIdx = searchName(AdjMatrix.names, startNode, AdjMatrix.nodeCount);
    push(&mainSt, nameIdx);
    isVisited[nameIdx] = 1;
    traverseDFS(AdjMatrix, &mainSt, isVisited, nameIdx, sortedNames); //traverses through the neighbors of the initial node

    while(!isStackEmpty(&mainSt)){ //reverses order of stack basically for output
        push(&finalSt, pop(&mainSt));
    }

    return finalSt;
}


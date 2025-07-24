#include "traversal_DFS.h"
#include "stack.c"
#include "main_helpers.c"


/*  Visits a node, then traverses through its neighbours on a graph through DFS
    @param AdjMatrix: the Adjacency Matrix representation of the graph
    @param MainSt: the stack where the nodes in the sequence are added
    @param isVisited: used as a checker for whether a given node has been visited or not 
    @param startNode: the name of the start node
    @returns the stack containing the DFS sequence
*/
void traverseDFS(AdjacencyMatrix AdjMatrix, stack *mainSt, int isVisited[], int nodeIndex){
    int i;
    for (i = 0; i < AdjMatrix.nodeCount; i++ )
    { 
        if (AdjMatrix.matrix[nodeIndex][i] == 1 && isVisited[i] != 1 ) //checks each neighbor of a node if it has been visited
        {               
            isVisited[i] = 1;
            push(mainSt, i);
            traverseDFS(AdjMatrix, mainSt, isVisited, i); //visits the node then traverses through its neighbors
        }
    }
}

/*  Facilitates a Depth First Search on a graph given a start node.
    @param AdjMatrix: the Adjacency Matrix representation of the graph
    @param startNode: the name of the start node
    @return the stack: containing the DFS sequence
*/
stack DFS(AdjacencyMatrix AdjMatrix, char startNode[]){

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
    traverseDFS(AdjMatrix, &mainSt, isVisited, nameIdx); //traverses through the neighbors of the initial node

    for(i = 0; i < AdjMatrix.nodeCount; i++){ //reverses order of stack basically for output
        push(&finalSt, pop(&mainSt));
    }

    return finalSt;
}


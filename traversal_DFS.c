#include "traversal_DFS.h"
#include "stack.c"
#include "main_helpers.c"

void traverseDFS(AdjacencyMatrix AdjMatrix, stack *mainSt, int isVisited[], int nodeIndex){
    int i;
    for (i = 0; i < AdjMatrix.nodeCount; i++ ){
        if (AdjMatrix.matrix[nodeIndex][i] == 1 && isVisited[i] != 1 ){
            isVisited[i] = 1;
            push(mainSt, i);
            traverseDFS(AdjMatrix, mainSt, isVisited, i);
        }
    }
}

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
    traverseDFS(AdjMatrix, &mainSt, isVisited, nameIdx);

    for(i = 0; i < AdjMatrix.nodeCount; i++){ //reverses order of stack basically for output
        push(&finalSt, pop(&mainSt));
    }

    return finalSt;
}


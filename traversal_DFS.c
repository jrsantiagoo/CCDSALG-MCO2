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
    
    //initialize needed stack
    createStack(&mainSt);
    createStack(&finalSt);

    nameIdx = searchName(AdjMatrix.names, startNode, AdjMatrix.nodeCount);
    push(&mainSt, nameIdx);
    isVisited[nameIdx] = 1;
    traverseDFS(AdjMatrix, &mainSt, isVisited, nameIdx);

    for(i = 0; i < AdjMatrix.nodeCount; i++){
        push(&finalSt, pop(&mainSt));
    }

    
    return finalSt;

    /*
    while (!isEmpty(&mainSt)){
        nameIdx = pop(&mainSt);
        if(!isVisited[nameIdx])
        {
            visitNodeDFS(&finalSt, isVisited, nameIdx);
            //enqueue unvisitied neighbors to the temporary queue
            for(i = 0; i < AdjMatrix.nodeCount; i++)
                if(AdjMatrix.matrix[nameIdx][i] == 1 && !isVisited[i])
                    enqueue(&tempSt, i);
            //sort temporary stack
            sortQueue(&tempSt, AdjMatrix.names);
            //enqueue sorted elements of temporary to the main stack
            while(!isEmpty(tempSt))
                enqueue(&mainSt, dequeue(&tempQ));
        }
    }*/
}


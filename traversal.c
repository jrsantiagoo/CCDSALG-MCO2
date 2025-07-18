#include "main.h"
#include "traversal.h"
#include "queue.c"
#include "main_helpers.c"

void visitNodeBFS(queue *Q, int isVisited[], int idx)
{
    isVisited[idx] = 1;
    enqueue(Q, idx);
}

void sortQueue(queue *Q, char nodeNames[][9])
{
    Str8    namesToSort[MAX_NODES], //array of names as basis for the sorting
            tempName; //for swapping
            /*Array to contain the elements of the queue
              needed since indices of the queue (head/tail) may differ from
              that of the namesToSort array
            */
    int     qArrToSort[MAX_NODES], 
            numNodes = Q->nodesCount,
            i, 
            j, 
            min, 
            tempNum; //for swapping

    for(i = 0; i < numNodes; i++)
    {   //copy queue elements and node names
        qArrToSort[i] = dequeue(Q);
        strcpy(namesToSort[i], nodeNames[qArrToSort[i]]);
    }

    for(i = 0; i < numNodes - 1; i++)
    {
        min = i;
        for(j = i + 1; j < numNodes; j++)
        {
            if(strcmp(namesToSort[j], namesToSort[min]) < 0)
                min = j;
        }

        if(min != i)
        {   //swap names
            strcpy(tempName, namesToSort[i]);
            strcpy(namesToSort[i], namesToSort[min]);
            strcpy(namesToSort[min], tempName);
            //swap elements of qArrToSort
            tempNum = qArrToSort[i];
            qArrToSort[i] = qArrToSort[min];
            qArrToSort[min] = tempNum;            
        }
    }

    //enqueue elements back to the queue
    for(i = 0; i < numNodes; i++)
        enqueue(Q, qArrToSort[i]);
}

queue BFS(AdjacencyMatrix AdjMatrix, char startNode[])
{
    int     isVisited[MAX_NODES], //checker for if the node was already visited
            i, 
            nameIdx; //index of names in the array of names in the Adjacency Matrix
    queue   mainQ, //main queue to be used for the BFS
            tempQ, //temporary queue to sort the elements before storing in main queue
            finalQ; //final queue containing the BFS sequence

    //set status of all nodes to unvisited
    for(i = 0; i < AdjMatrix.nodeCount; i++)
        isVisited[i] = 0;
    
    //initialize needed queues
    create(&mainQ);
    create(&tempQ);
    create(&finalQ);

    nameIdx = searchName(AdjMatrix.names, startNode, AdjMatrix.nodeCount);
    enqueue(&mainQ, nameIdx); //enqueue the start node
    while(!isEmpty(mainQ))
    {        
        nameIdx = dequeue(&mainQ);
        if(!isVisited[nameIdx])
        {
            visitNodeBFS(&finalQ, isVisited, nameIdx);
            //enqueue unvisitied neighbors to the temporary queue
            for(i = 0; i < AdjMatrix.nodeCount; i++)
                if(AdjMatrix.matrix[nameIdx][i] == 1 && !isVisited[i])
                    enqueue(&tempQ, i);
            //sort temporary queue
            sortQueue(&tempQ, AdjMatrix.names);
            //enqueue sorted elements of temporary to the main queue
            while(!isEmpty(tempQ))
                enqueue(&mainQ, dequeue(&tempQ));
        }
    }

    return finalQ;
}
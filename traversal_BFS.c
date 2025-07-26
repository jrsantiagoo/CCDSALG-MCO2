/*  Programmer: Santiago
    Code Tester: Ponce, Santiago, Sy
*/

#include "traversal_BFS.h"
#include "queue.c"
#include "main_helpers.c"

/*  Marks a node as visited and adds the node to the final sequence queue.
    @param Q the address of the final sequence queue
    @param isVisited the array that the visit status of a node
    @param node the node that was visited
    @return void
*/
void visitNodeBFS(queue *Q, 
                  int   isVisited[], 
                  int   node)
{
    isVisited[node] = 1;
    enqueue(Q, node);
}

/*  Sorts the elements of a queue
    @param Q the address of the queue
    @param nodeNames the string array of node names
    @return void
*/
void sortQueue(queue  *Q, 
               char   nodeNames[][9])
{
    Str8    namesToSort[MAX_NODES], //array of names as basis for the sorting
            tempName; //for swapping
            /*Array to contain the elements of the queue
              needed since indices of the queue (head/tail) may differ from
              that of the namesToSort array.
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
    //selection sort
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

/*  Facilitates a Breadth First Search on a graph given a start node.
    @param AdjMatrix the Adjacency Matrix representation of the graph
    @param startNode the name of the start node
    @return the queue containing the BFS sequence
*/
queue BFS(AdjacencyMatrix AdjMatrix, 
          char            startNode[])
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
    createQueue(&mainQ);
    createQueue(&tempQ);
    createQueue(&finalQ);

    nameIdx = searchName(AdjMatrix.names, startNode, AdjMatrix.nodeCount);
    enqueue(&mainQ, nameIdx); //enqueue the start node
    while(!isQueueEmpty(mainQ))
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
            while(!isQueueEmpty(tempQ))
                enqueue(&mainQ, dequeue(&tempQ));
        }
    }

    return finalQ;
}
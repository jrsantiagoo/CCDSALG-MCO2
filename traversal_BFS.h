#include "main.h"
#include "queue.h"

void visitNodeBFS(queue *Q, int isVisited[], int node);
void sortQueue(queue *Q, char nodeNames[][9]);
queue BFS(AdjacencyMatrix AdjMatrix, char startNode[]);
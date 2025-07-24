#include "main.h"
#include "stack.h"

stack DFS(AdjacencyMatrix AdjMatrix, char startNode[]);
void traverseDFS(AdjacencyMatrix AdjMatrix, stack *mainSt, int isVisited[], int nodeIndex);
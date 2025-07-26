#include "main.h"
#include "stack.h"

void traverseDFS(AdjacencyMatrix AdjMatrix, stack *mainSt, int isVisited[], int nodeIndex, char sortedNames[][9]);
stack DFS(AdjacencyMatrix AdjMatrix, char startNode[], char sortedNames[][9]);
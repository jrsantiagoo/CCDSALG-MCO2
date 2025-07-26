#include "main.h"
#include "stack.h"

stack DFS(AdjacencyMatrix AdjMatrix, char startNode[], Str8 sortedNames[]);
void traverseDFS(AdjacencyMatrix AdjMatrix, stack *mainSt, int isVisited[], int nodeIndex, Str8 sortedNames[]);
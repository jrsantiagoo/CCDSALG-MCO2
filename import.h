#define IMPORT_H
#include "main.h"

int findOrAdd(char *name, Node AdjList[], int *count);
void addNeighbor(Node *node, char *name);
int ReadInputFile(char*fileName, Node AdjList[], int *AdjListCount);
#define IMPORT_H
#include <string.h>
#include "main.h"

int findOrAdd(char *name, Node AdjList[], int *count);
void addNeighbor(Node *node, char *name);
void import(Node AdjList[], int *AdjListCount);
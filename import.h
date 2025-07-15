#define IMPORT_H
#include <string.h>
#include "main.h"

int findOrAdd(Str8 name, Node AdjList[], int *count);
void addNeighbor(Node *from, Node *to);
void import(Node AdjList[], int *AdjListCount);
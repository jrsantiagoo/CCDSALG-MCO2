#include "main.h"

void getGraphName(char *inputFilename, char *graphName);
int searchName(char names[][9], char key[], int namesCount);
void sortNames(char sorted[][9], char unsorted[][9], int n);
int hasEdges(AdjacencyMatrix AdjMatrix);
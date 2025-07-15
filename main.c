#include <stdio.h>
#include "import.h"

void printGraph(Node AdjList[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s -> ", AdjList[i].name);
        if (AdjList[i].neighbor)
            printf("%s\n", AdjList[i].neighbor->name);
        else
            printf("NULL\n");
    }
}

int main()
{
    Node AdjList[20];
    int AdjListCount;
    AdjacencyMatrix AdjMatrix;

    import(AdjList, &AdjListCount);
    printGraph(AdjList, AdjListCount);
}
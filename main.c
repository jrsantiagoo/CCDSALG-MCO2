#include <stdio.h>
#include "import.h"

void printGraph(Node AdjList[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s", AdjList[i].name);
        Neighbor *curr = AdjList[i].neighbors;
        while (curr) {
            printf(" -> %s", curr->node->name);
            curr = curr->next;
        }
        printf("\n");
    }
}


int main() {
    Node AdjList[20];
    int AdjListCount = 0;

    import(AdjList, &AdjListCount);
    printGraph(AdjList, AdjListCount);

    return 0;
}

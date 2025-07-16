#include <stdio.h>
#include "import.c"

void printGraph(Node AdjList[], int count) {
    for (int i = 0; i < count; i++) 
    {
        printf("%s", AdjList[i].name);
        Node *curr = AdjList[i].neighbors;
        while (curr) 
        {
            printf(" -> %s", curr->name);
            curr = curr->neighbors;
        }
        printf("\n");
    }
}

int main() {
    Node AdjList[20];
    int AdjListCount = 0;
    Str20 fileName;

    printf("IMPORT\n");
    printf("Enter filename (including extension): ");
    scanf("%s", fileName);

    if(ReadInputFile(fileName, AdjList, &AdjListCount))
    {   
        printGraph(AdjList, AdjListCount);
    }

    return 0;
}

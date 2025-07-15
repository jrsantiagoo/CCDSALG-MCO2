#include "import.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int findOrAdd(Str8 name, Node AdjList[], int *count) 
{
    for (int i = 0; i < *count; i++) 
    {
        if (strcmp(AdjList[i].name, name) == 0)
            return i;
    }
    strcpy(AdjList[*count].name, name);
    AdjList[*count].neighbors = NULL;
    (*count)++;
    return (*count) - 1;
}

void addNeighbor(Node *from, Node *to) 
{
    Neighbor *newN = malloc(sizeof(Neighbor));
    if (newN) {
        newN->node = to;
        newN->next = NULL;

        if (from->neighbors == NULL) 
        {
            from->neighbors = newN;
        } 
        else 
        {
            Neighbor *curr = from->neighbors;
            while (curr->next != NULL)
                curr = curr->next;
            curr->next = newN;
        }
    }
}


void import(Node AdjList[], int *AdjListCount) {
    FILE *fp;
    char fileName[21];
    char line[200];
    int lineCount = 0;
    int actualCount = 0;

    printf("IMPORT\n");
    printf("Enter filename (including extension): ");
    scanf("%20s", fileName);

    fp = fopen(fileName, "rt");
    if (!fp) 
    {
        printf("File open error.\n");
        return;
    }

    fscanf(fp, "%d", &lineCount);
    fgetc(fp); // consume newline

    for (int i = 0; i < lineCount; i++) 
    {
        if (!fgets(line, sizeof(line), fp)) continue;

        char *fromName = strtok(line, " \n");
        int fromIdx = findOrAdd(fromName, AdjList, &actualCount);

        char *toName = strtok(NULL, " \n");
        while (toName && strcmp(toName, "-1") != 0) 
        {
            int toIdx = findOrAdd(toName, AdjList, &actualCount);
            addNeighbor(&AdjList[fromIdx], &AdjList[toIdx]);
            toName = strtok(NULL, " \n");
        }
    }

    fclose(fp);
    *AdjListCount = actualCount;
    printf("Import completed. Unique nodes: %d\n", *AdjListCount);
}
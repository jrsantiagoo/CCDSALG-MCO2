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
        if (!fgets(line, sizeof(line), fp)) continue; //if we can't read a line, skip the entire iteration of this loop

        char *fromName = strtok(line, " \n"); //delimeter is both the " " and the "\n" characters
        int fromIdx = findOrAdd(fromName, AdjList, &actualCount);
        char *toName = strtok(NULL, " \n"); //delimeter is both the " " and the "\n" characters

        while (toName && strcmp(toName, "-1") != 0) //the loop will continue if there are more neighbors in the line
        {
            int toIdx = findOrAdd(toName, AdjList, &actualCount); //gets the index of the neighboring node
            addNeighbor(&AdjList[fromIdx], &AdjList[toIdx]); //links the current node to its neighbor by creating a new Neighbor node and appending it to the from node's list.
            toName = strtok(NULL, " \n"); //gets the next token in the line
        }
    }

    fclose(fp);
    *AdjListCount = actualCount;
    printf("Import completed. Unique nodes: %d\n", *AdjListCount);
}
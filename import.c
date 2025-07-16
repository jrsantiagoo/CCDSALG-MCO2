#include "import.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int findOrAdd(char *name, Node AdjList[], int *count) 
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

void addNeighbor(Node *node, char *name) 
{
    Node *newN = malloc(sizeof(Node));
    if(newN != NULL) 
    {
        strcpy(newN->name, name);
        newN->neighbors = NULL;

        if (node->neighbors == NULL) 
        {
            node->neighbors = newN;
        }
    }
}


int ReadInputFile(char *fileName, Node AdjList[], int *AdjListCount) 
{
    FILE *fp;
    char    line[200];
    Str8    neighborName,
            fromName;
    int     lineCount = 0,
            actualCount = 0,
            fromIdx;

    fp = fopen(fileName, "rt");
    if (fp != NULL) 
    {
        fscanf(fp, "%d", &lineCount);
        fgetc(fp); // consume newline

        for (int i = 0; i < lineCount; i++) 
        {
            if (!fgets(line, sizeof(line), fp)) continue; //if we can't read a line, skip the entire iteration of this loop

            strcpy(fromName, strtok(line, " \n")); //delimeter is both the " " and the "\n" characters
            fromIdx = findOrAdd(fromName, AdjList, &actualCount);
            
            Node *current = &AdjList[fromIdx];
            do
            {
                strcpy(neighborName, strtok(NULL, " \n")); //delimeter is both the " " and the "\n" characters
                if(strcmp(neighborName, "-1") != 0)
                {
                    addNeighbor(current, neighborName);
                    current = current->neighbors;
                }
            } while(strcmp(neighborName, "-1") != 0);
        }

        fclose(fp);
        *AdjListCount = actualCount;
        printf("Import completed. Unique nodes: %d\n", *AdjListCount);
        return 1;
    }
    else
    {
        printf("Error: \"%s\" not found!\n", fileName);
        return 0;
    }
}
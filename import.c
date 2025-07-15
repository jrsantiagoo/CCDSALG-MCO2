#include "import.h"
#include <stdio.h>
#include <string.h>

int findOrAdd(Str8 name, Node AdjList[], int *count) 
{
    for (int i = 0; i < *count; i++) {
        if (strcmp(AdjList[i].name, name) == 0)
            return i;
    }
    strcpy(AdjList[*count].name, name);
    AdjList[*count].neighbor = NULL;
    (*count)++;
    return (*count) - 1;
}

void import(Node AdjList[], int *AdjListCount)
{
    FILE    *fp;
    char    fileName[21],
            line[200];
    int     i, 
            lineCount = 0,
            actualCount = 0;

    printf("EXPORT\n");
    do
    {
        printf("Enter filename (including extension): ");
        scanf("%20s", fileName);

        if (strlen(fileName) >= 20)
            printf("Filename is too long, maximum of 20 characters only.\n");
    }
    while(strlen(fileName) >= 20);

    printf("\nExporting...");
    fp = fopen(fileName, "rt");

    fscanf(fp, "%d", &lineCount);
    fgetc(fp);
    
    for (int i = 0; i < lineCount; i++) 
    {
        fgets(line, sizeof(line), fp);

        char *fromName = strtok(line, " \n");
        int fromIdx = findOrAdd(fromName, AdjList, &actualCount);

        char *toName = strtok(NULL, " \n");
        while (toName && strcmp(toName, "-1") != 0) 
        {
            int toIdx = findOrAdd(toName, AdjList, &actualCount);

            // Only store the first neighbor (your structure supports only 1)
            if (AdjList[fromIdx].neighbor == NULL)
                AdjList[fromIdx].neighbor = &AdjList[toIdx];

            toName = strtok(NULL, " \n");
        }
    }

    fclose(fp);
    *AdjListCount = actualCount;
}
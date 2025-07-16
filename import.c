#include "import.h"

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

/*  Adds a neighbor to a linked list
    @param node the address of the node where the address of the new node will be stored
    @param name the name of the new node
    @return void
*/
void addNeighbor(Node *node, char *name) 
{
    Node *newN = malloc(sizeof(Node)); //create new node
    if(newN != NULL) 
    {
        strcpy(newN->name, name);
        newN->neighbors = NULL;

        if (node->neighbors == NULL) 
        {   //link the previous node to the new one
            node->neighbors = newN;
        }
    }
}

/*  Reads an input file and stores the information in an Adjacency List.
    @param fileName the name of the file
    @param AdjList the Adjacency List
    @param nodeCount the address of the number of nodes
    @return 1 if successfully imported or 0 if not
*/
int ReadInputFile(char *fileName, Node AdjList[], int *nodeCount) 
{
    FILE    *fp;
    char    line[200];
    Str8    neighborName,
            nodeName;
    int     lineCount = 0,
            actualCount = 0,
            nodeIdx;

    fp = fopen(fileName, "rt");
    if (fp != NULL) 
    {
        fscanf(fp, "%d", &lineCount); //get number of nodes
        fgetc(fp); //consume newline

        for (int i = 0; i < lineCount; i++) 
        {   //read entire line in the textfile
            if (!fgets(line, sizeof(line), fp)) continue; //if we can't read a line, skip the entire iteration of this loop
            //get the name of the node
            strcpy(nodeName, strtok(line, " \n")); //delimeter is both the " " and the "\n" characters
            nodeIdx = findOrAdd(nodeName, AdjList, &actualCount);
            
            Node *current = &AdjList[nodeIdx];
            do
            {   //get name of the neighbor
                strcpy(neighborName, strtok(NULL, " \n")); //delimeter is both the " " and the "\n" characters
                if(strcmp(neighborName, "-1") != 0)
                {
                    addNeighbor(current, neighborName);
                    //get the address of the recently added neighbor in case another will be added
                    current = current->neighbors;
                }
            } while(strcmp(neighborName, "-1") != 0);
        }

        fclose(fp);
        *nodeCount = actualCount;
        printf("Import completed. Unique nodes: %d\n", *nodeCount);
        return 1;
    }
    else
    {
        printf("File %s not found.\n", fileName);
        return 0;
    }
}
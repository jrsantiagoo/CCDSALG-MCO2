/*  Programmer: Ponce, Santiago, Sy
    Code Tester: Ponce, Santiago, Sy
*/

#ifndef HELPERS_C
#define HELPERS_C
#include "main_helpers.h"
#include "main.h"

/*  Gets the name of a graph based on the filename.
    @param inputFilename the name of the input file
    @param graphName the name of the graph
    @return void
*/
void getGraphName(char *inputFilename, 
                  char *graphName)
{
    graphName[0] = inputFilename[0];
    graphName[1] = '\0';
    if(graphName[0] >= 'a')
    {
        graphName[0] -= 'a' - 'A';
    }
}

/*  Searches for a name in an array of names.
    @param names the array of names
    @param key the name to be searched for
    @param namesCount the number of names
    @return the index if found or -1 if not found
*/
int searchName(char  names[][9], 
               char  key[], 
               int   namesCount)
{
    int i = 0, 
        found = 0;

    while(i < namesCount && !found)
    {
        if(strcmp(key, names[i]) == 0)
            found = 1;
        else
            i++;
    }

    if(found)
        return i;
    else
        return -1;
}

/*  Takes an array of names and stores a sorted 
    version of the array in a new array of names.
    @param sorted the array where the sorted names will be stored
    @param unsorted the given unsorted array of names
    @param n the number of names
    @return void
*/
void sortNames(char  sorted[][9], 
               char  unsorted[][9], 
               int   n)
{
    int   i,
          j,
          minIdx;
    Str8  temp;

    //Copy unsorted to sorted
    for (i = 0; i < n; i++) 
        strcpy(sorted[i], unsorted[i]); 
    
    //Selection Sort
    for (i = 0; i < n - 1; i++) 
    {
        minIdx = i;
        for (j = i + 1; j < n; j++) 
        {
            if (strcmp(sorted[j], sorted[minIdx]) < 0) 
                minIdx = j;
        }
        // Swap if needed
        if (minIdx != i) 
        {
            strcpy(temp, sorted[i]);
            strcpy(sorted[i], sorted[minIdx]);
            strcpy(sorted[minIdx], temp);
        }
    }
}
#endif
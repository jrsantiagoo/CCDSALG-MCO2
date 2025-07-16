#include "main_helpers.h"

/*  Searches for a name in an array of names.
    @param names the array of names
    @param key the name to be searched for
    @param namesCount the number of names
    @return the index if found or -1 if not found
*/
int searchName(char names[][9], char key[], int namesCount)
{
    int i = 0, found = 0;

    while(i < namesCount && !found)
    {
        if(strcmp(key, names[i]) == 0)
        {
            found = 1;
        }
        else
            i++;
    }

    if(found)
        return i;
    else
        return -1;
}

void sortNames(/*insert parameters*/)
{
    //insert code
}
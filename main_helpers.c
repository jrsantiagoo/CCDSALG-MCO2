#include "main_helpers.h"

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
#include <stdlib.h>

void    free_2darr(char **strings)
{
    int i = 0;
    while (strings[i])
    {
        free(strings[i]);
        i++;
    }
    free(strings);
}
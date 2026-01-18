#include <stdio.h>

static int is_valid_char(char c)
{
    if (c == '0' || c == '1'
        || c == 'N' || c == 'S'
        || c == 'E' || c == 'W' || c == ' ')
        return (1);
    else
        return (0);
}

int validchars(char **map)
{
    int x;
    int y;

    x = 0;
    y = 0;
    while(map[y] != NULL)
    {
        x = 0;
        while(map[y][x] != '\0')
        {
            if (!is_valid_char(map[y][x]))
                return (0);
            else
                x++;
        }
        y++;
    }
    return (1);
}
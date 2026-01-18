#include "validator.h"

int surroundedbywalls(char **map)
{
    int y;
    int x;

    y = 0;
    x = 0;
    while(map[y])
    {
        x = 0;
        while(map[y][x] != '\0')
        {
            if (map[y][x] == '0' || map[y][x] == 'N' 
                || map[y][x] == 'S' || map[y][x] == 'E' 
                || map[y][x] == 'W')
            {
                if (is_next_to_space(map, y, x))
                    return (0);
            }
            x++;
        }
        y++;
    }
    return (1);
}
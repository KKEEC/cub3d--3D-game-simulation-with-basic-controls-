#include "../../utils/utils.h"

int is_next_to_space(char **map, int y, int x)
{
    if (x > 0 && map[y][x - 1] == ' ')
        return (1);     
    if (map[y][x + 1] == ' ' || map[y][x + 1] == '\0')
        return (1);
    if (y > 0 && (x >= (int)ft_strlen(map[y - 1]) || map[y - 1][x] == ' '))
        return (1);
    if (map[y + 1] == NULL || x >= (int)ft_strlen(map[y + 1]) || map[y + 1][x] == ' ')
        return (1);
    return (0);
}
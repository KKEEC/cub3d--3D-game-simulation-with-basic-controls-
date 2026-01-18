#include "validator.h"

static int is_player_position_valid(char **map, int posy, int posx)
{
    int y = posy;
    int x = posx;
    int moves;

    if (is_next_to_space(map, y, x))
        return (0);
    moves = 0;
    if (x > 0 && map[y][x - 1] == '0')
        moves++;
    if (map[y][x + 1] == '0')
        moves++;
    if (y > 0 && map[y - 1][x] == '0')
        moves++;
    if (map[y + 1] && map[y + 1][x] == '0')
        moves++;
    if (moves == 0)
        return (0);
    
    return (1);
}

int is_pos_valid_at_position(char **map, int player_x, int player_y)
{
    return is_player_position_valid(map, player_y, player_x);
}

int is_pos_valid(char **map)
{
    int y;
    int x;

    y = 0;
    x = 0;
    while(map[y])
    {
        x = 0;
        while(map[y][x])
        {
            if (map[y][x] == 'N' || map[y][x] == 'S'
                || map[y][x] == 'E' || map[y][x] == 'W')
                {
                    if (is_player_position_valid(map, y, x))
                    {
                        return (1);
                    }
                    else
                        return (0);
                }
            x++;
        }
        y++;
    }
    return (0);
}
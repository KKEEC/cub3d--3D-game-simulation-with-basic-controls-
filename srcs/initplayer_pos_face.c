#include "../cub3d.h"

void    initplayer_pos_face(char **map, t_scene *scene)
{
    int x;
    int y;

    x = 0;
    y = 0;
    while(map[y])
    {
        x = 0;
        while(map[y][x])
        {
            if (map[y][x] == 'N' || map[y][x] == 'S'
                || map[y][x] == 'E' || map[y][x] == 'W')
                {
                    scene->pos_x = x;
                    scene->pos_y = y;
                    scene->face = map[y][x];
                    map[y][x] = '0';  // Replace player character with empty space
                }
            x++;
        }
        y++;
    }
}

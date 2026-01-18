#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include "../cub3d.h"
#include "../utils/get_next_line/get_next_line.h"

void    init_from_cub(char *map_path, t_scene *scene)
{
    int fd;

    fd = 0;
    fd = open(map_path, O_RDONLY);
    if (fd < 0)
    {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    printf("file opened\n");
    char *line;
    line = get_next_line(fd);
    while(line)
    {
        if (line[0] == '\n')
        {
            printf("newline detected\n");
            free(line);
            line = get_next_line(fd);
            continue ;    
        }
        else if (line[0] == 'N' && line[1] == 'O')
            save_north(line, scene);
        else if (line[0] == 'S' && line[1] == 'O')
            save_south(line, scene);
        else if (line[0] == 'W' && line[1] == 'E')
            save_west(line, scene);
        else if (line[0] == 'E' && line[1] == 'A')
            save_east(line, scene);
        else if (line[0] == 'F')
            save_floor(line, scene);
        else if (line[0] == 'C')
            save_ceiling(line, scene);
        else
        {
            while(line)
            {
                save_map(line, scene);
                free(line);
                line = get_next_line(fd);
            }
        }
        if (line)
        {
            free(line);
            line = get_next_line(fd);
        }
        else
            break ;
        
    }
    close(fd);
}
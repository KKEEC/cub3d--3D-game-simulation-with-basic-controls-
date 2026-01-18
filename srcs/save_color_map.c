#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../cub3d.h"
#include "../utils/utils.h"


void save_floor(char *line, t_scene *scene)
{
    (void)scene;
    int i;
    i = 0;
    while(line[i] && (line[i] == 'F' || line[i] == ' '))
        i++;
    char **splitstr;
    splitstr = ft_split(&line[i], ',');
    int j = 0;
    while(splitstr[j] != NULL && j < 3)
    {
        scene->floorcolor[j] = ft_atoi(splitstr[j]);
        j++;
    }
    free_2darr(splitstr);
    printf("floor R:%d G:%d B:%d \n", scene->floorcolor[0], scene->floorcolor[1], scene->floorcolor[2]);
}

void save_ceiling(char *line, t_scene *scene)
{
    (void)scene;
    int i;
    i = 0;
    while(line[i] && (line[i] == 'C' || line[i] == ' '))
        i++;
    char **splitstr;
    splitstr = ft_split(&line[i], ',');
    int j = 0;
    while(splitstr[j] != NULL && j < 3)
    {
        scene->ceilingcolor[j] = ft_atoi(splitstr[j]);
        j++;
    }
    free_2darr(splitstr);
    printf("ceiling R:%d G:%d B:%d \n", scene->ceilingcolor[0], scene->ceilingcolor[1], scene->ceilingcolor[2]);
}


void   save_map(char *line, t_scene *scene)
{
    static int  map_count;
    char **new_map;
    int len;

    len = ft_strlen(line);
    if (len > 0 && line[len - 1] == '\n')
        line[len - 1] = '\0';
    
    map_count++;
    new_map = malloc(sizeof(char *) * (map_count + 1));
    int i = 0;
    while (i < map_count - 1)   
    {
        new_map[i] = scene->map[i];
        i++;
    }
    new_map[map_count - 1] = ft_strdup(line);
    new_map[map_count] = NULL;
    if (scene->map)
        free(scene->map);
    scene->map = new_map;
}
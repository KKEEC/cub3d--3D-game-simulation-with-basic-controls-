#include <stdio.h>
#include "../cub3d.h"
#include "../utils/utils.h"


void save_north(char *line, t_scene *scene)
{
    int i;
    int len;

    i = 0;
    while(line[i] && (line[i] == 'N' || line[i] == 'O' || line[i] == ' '))
        i++;
    scene->northtexture = ft_strdup(line + i);
    
    // Strip newline if present
    len = ft_strlen(scene->northtexture);
    if (len > 0 && scene->northtexture[len - 1] == '\n')
        scene->northtexture[len - 1] = '\0';
        
    printf("north texture:%s\n", scene->northtexture);
}

void save_south(char *line, t_scene *scene)
{
    int i;
    int len;

    i = 0;
    while(line[i] && (line[i] == 'S' || line[i] == 'O' || line[i] == ' '))
        i++;
    scene->southtexture = ft_strdup(line + i);
    
    // Strip newline if present
    len = ft_strlen(scene->southtexture);
    if (len > 0 && scene->southtexture[len - 1] == '\n')
        scene->southtexture[len - 1] = '\0';
        
    printf("south texture:%s\n", scene->southtexture);
}

void save_west(char *line, t_scene *scene)
{
    int i;
    int len;

    i = 0;
    while(line[i] && (line[i] == 'W' || line[i] == 'E' || line[i] == ' '))
        i++;
    scene->westtexture = ft_strdup(line + i);
    
    // Strip newline if present
    len = ft_strlen(scene->westtexture);
    if (len > 0 && scene->westtexture[len - 1] == '\n')
        scene->westtexture[len - 1] = '\0';
        
    printf("west texture:%s\n", scene->westtexture);
}

void save_east(char *line, t_scene *scene)
{
    int i;
    int len;

    i = 0;
    while(line[i] && (line[i] == 'E' || line[i] == 'A' || line[i] == ' '))
        i++;
    scene->easttexture = ft_strdup(line + i);
    
    // Strip newline if present
    len = ft_strlen(scene->easttexture);
    if (len > 0 && scene->easttexture[len - 1] == '\n')
        scene->easttexture[len - 1] = '\0';
        
    printf("East texture:%s\n", scene->easttexture);
}
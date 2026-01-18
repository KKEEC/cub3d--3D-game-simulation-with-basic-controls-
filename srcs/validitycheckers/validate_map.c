#include <stdio.h>
#include "../../cub3d.h"
#include "validator.h"


int    validate_map(t_scene *scene)
{
    if (!validchars(scene->map))
    {
        printf("Error! Invalid chars in map\n");
        return (0);
    }
    if (!surroundedbywalls(scene->map))
    {
        printf("Maps not enclosed by walls\n");
        return (0);
    }
    return (1);
}
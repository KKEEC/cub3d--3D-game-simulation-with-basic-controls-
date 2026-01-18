#include "../../cub3d.h"
#include <stdio.h>
#include <stdlib.h>

int init_mlx(t_scene *scene)
{
    scene->mlx_ptr = mlx_init();
    if (!scene->mlx_ptr)
    {
        printf("Error: Failed to initialize MLX\n");
        return (0);
    }
    scene->win_ptr = mlx_new_window(scene->mlx_ptr, WIN_WIDTH, WIN_HEIGHT, "cub3d");
    if (!scene->win_ptr)
    {
        printf("Error: Failed to create windows\n");
        free(scene->mlx_ptr);
        return (0);
    }
    return (1);
}
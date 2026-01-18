#include <stdlib.h>
#include "../cub3d.h"

void free_scene(t_scene *scene)
{
    if (scene->northtexture)
        free(scene->northtexture);
    if (scene->southtexture)
        free(scene->southtexture);
    if (scene->westtexture)
        free(scene->westtexture);
    if (scene->easttexture)
        free(scene->easttexture);
    if (scene->map)
    {
        int i = 0;
        while(scene->map[i])
        {
            free(scene->map[i]);
            i++;
        }
        free(scene->map);
    }
    
    // Free texture images (safe to call even if NULL)
    if (scene->north_img)
        mlx_destroy_image(scene->mlx_ptr, scene->north_img);
    if (scene->south_img)
        mlx_destroy_image(scene->mlx_ptr, scene->south_img);
    if (scene->west_img)
        mlx_destroy_image(scene->mlx_ptr, scene->west_img);
    if (scene->east_img)
        mlx_destroy_image(scene->mlx_ptr, scene->east_img);
    
    // Free image buffer for raycasting
    if (scene->img_ptr)
        mlx_destroy_image(scene->mlx_ptr, scene->img_ptr);
        
    if (scene->win_ptr)
        mlx_destroy_window(scene->mlx_ptr, scene->win_ptr);
    if (scene->mlx_ptr)
    {
        mlx_destroy_display(scene->mlx_ptr);
        free(scene->mlx_ptr);
    }
    if (scene)
        free(scene);
    
}
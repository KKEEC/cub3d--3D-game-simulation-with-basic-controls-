#include "../../cub3d.h"
#include <stdio.h>
#include <stdlib.h>


void load_textures(t_scene *scene)
{
    int width, height;
    
    printf("Loading textures...\n");
    scene->north_img = mlx_xpm_file_to_image(scene->mlx_ptr, scene->northtexture, &width, &height);
    if (!scene->north_img)
    {
        printf("Error: Failed to load north texture: %s\n", scene->northtexture);
        free_scene(scene);
        exit(1);
    }  
    scene->south_img = mlx_xpm_file_to_image(scene->mlx_ptr, scene->southtexture, &width, &height);
    if (!scene->south_img)
    {
        printf("Error: Failed to load south texture: %s\n", scene->southtexture);
        free_scene(scene);
        exit(1);
    }
    scene->west_img = mlx_xpm_file_to_image(scene->mlx_ptr, scene->westtexture, &width, &height);
    if (!scene->west_img)
    {
        printf("Error: Failed to load west texture: %s\n", scene->westtexture);
        free_scene(scene);
        exit(1);
    }
    scene->east_img = mlx_xpm_file_to_image(scene->mlx_ptr, scene->easttexture, &width, &height);
    if (!scene->east_img)
    {
        printf("Error: Failed to load east texture: %s\n", scene->easttexture);
        free_scene(scene);
        exit(1);
    }
    printf("All textures sucessfully loaded\n");
}

void    initialise_game_env(t_scene *scene)
{
    if (!init_mlx(scene))
    {
        printf("Graphics initialization failed!\n");
        return;
    }
    load_textures(scene);
    init_player_raycasting(scene);
    render_raycast_view(scene);
    handle_events(scene);
    mlx_loop(scene->mlx_ptr);
}
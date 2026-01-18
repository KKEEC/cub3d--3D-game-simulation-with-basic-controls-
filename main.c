#include <stdio.h>
#include <stdlib.h>
#include "./utils/utils.h"
#include "cub3d.h"

static void    printusage(int argc)
{
    if (argc > 2)
        printf("Too many arguments\n");
    printf("Error. usage ./cub3D <path_to_.cub_file>\n");
    exit(EXIT_FAILURE);
}

static int valid_extension(char *argv)
{
    int len;
    len = ft_strlen(argv);
    if (len < 4)
        return 0;
    int index;
    index = len - 4;
    if (argv[index] == '.' && argv[index + 1] == 'c' && argv[index + 2] == 'u' 
        && argv[index + 3] == 'b')
        return (1);
    else
        return (0);
}

void    init_scene_to_null(t_scene *scene)
{
    scene->map = NULL;
    // Initialize MLX pointers to NULL
    scene->mlx_ptr = NULL;
    scene->win_ptr = NULL;
    scene->img_ptr = NULL;
    scene->north_img = NULL;
    scene->south_img = NULL;
    scene->west_img = NULL;
    scene->east_img = NULL;
    
    // Initialize raycasting values
    scene->player_x = 0.0;
    scene->player_y = 0.0;
    scene->player_angle = 0.0;
    scene->fov = 0.0;
}


int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    t_scene *scene;

    if (argc != 2)
        printusage(argc);
    if (!valid_extension(argv[1]))
        exit(printf("Invalid extension map should have .cub\n"));
    scene = (t_scene *)malloc(sizeof(t_scene));
    init_scene_to_null(scene);
    
    init_from_cub(argv[1], scene);
    int i = 0;
    while(scene->map[i])
    {
        printf("%s\n", scene->map[i]);
        i++;
    }
    // Validate player count before parsing (while N/S/E/W are still in map)
    if (countplayer(scene->map) != 1)
    {
        printf("THere is no player or more than 1 player\n");
        free_scene(scene);
        return (1);
    }
    initplayer_pos_face(scene->map, scene);
    printf("player x: %d y: %d and face: %c\n", scene->pos_x, scene->pos_y, scene->face);
    // Validate player position after parsing
    if (!is_pos_valid_at_position(scene->map, scene->pos_x, scene->pos_y))
    {
        printf("Error! no room for player to move\n");
        free_scene(scene);
        return (1);
    }
    if (!validate_map(scene))
    {
        free_scene(scene);
        return (1);
    }
    printf("player x: %d y: %d and face: %c\n", scene->pos_x, scene->pos_y, scene->face);
    initialise_game_env(scene);
    free_scene(scene);
    return (0);
}
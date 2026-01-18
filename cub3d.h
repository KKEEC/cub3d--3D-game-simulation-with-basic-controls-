#ifndef CUB_3D_H
#define CUB_3D_H

#include "./minilibx-linux/mlx.h"

// Window constants
#define WIN_WIDTH 800
#define WIN_HEIGHT 600


typedef struct s_scene
{
    char *northtexture;
    char *southtexture;
    char *westtexture;
    char *easttexture;

    int floorcolor[3];
    int ceilingcolor[3];
    char **map;
    int pos_x;
    int pos_y;
    char face;
    
    // Raycasting components
    double player_x;    // Player position in map coordinates (float)
    double player_y;
    double player_angle; // Player viewing angle in radians
    double fov;         // Field of view in radians
    
    // MLX components - what do you think each one does?
    void *mlx_ptr;    // Main MLX instance
    void *win_ptr;    // Window pointer
    void *img_ptr;    // Image buffer
    char *img_data;   // Raw pixel data
    
    // Texture images loaded from .xpm files
    void *north_img;  // Loaded from northtexture path
    void *south_img;  // Loaded from southtexture path
    void *west_img;   // Loaded from westtexture path
    void *east_img;   // Loaded from easttexture path
} t_scene;


void    init_from_cub(char *map_path, t_scene *scene);
void save_north(char *line, t_scene *scene);
void save_south(char *line, t_scene *scene);
void save_west(char *line, t_scene *scene);
void save_east(char *line, t_scene *scene);
void save_floor(char *line, t_scene *scene);
void save_ceiling(char *line, t_scene *scene);
void   save_map(char *line, t_scene *scene);
void free_scene(t_scene *scene);
int    validate_map(t_scene *scene);
int    countplayer(char **map);
int    is_pos_valid_at_position(char **map, int player_x, int player_y);
void    initplayer_pos_face(char **map, t_scene *scene);

// Graphics functions
int     init_mlx(t_scene *scene);
void    handle_events(t_scene *scene);
void    load_textures(t_scene *scene);
void    initialise_game_env(t_scene *scene);

// Raycasting functions
void    init_player_raycasting(t_scene *scene);
void    render_raycast_view(t_scene *scene);

#endif
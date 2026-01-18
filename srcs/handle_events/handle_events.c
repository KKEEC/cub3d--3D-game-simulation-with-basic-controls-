#include "../../cub3d.h"
#include "../../utils/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

int	close_window(void *param)
{
    t_scene *scene;
    scene = (t_scene *)param;
	free_scene(scene);
	exit(EXIT_SUCCESS);
}

void    handle_escape(t_scene *scene)
{
    free_scene(scene);
    exit(EXIT_SUCCESS);
}

// Check if a position is valid (not a wall)
int is_valid_position(t_scene *scene, double x, double y)
{
    int map_x = (int)x;
    int map_y = (int)y;
    
    // Check bounds
    if (map_y < 0 || map_x < 0)
        return (0);
    
    // Check if we have a map at this position
    if (!scene->map[map_y] || map_x >= (int)ft_strlen(scene->map[map_y]))
        return (0);
        
    // Check if it's not a wall
    return (scene->map[map_y][map_x] != '1');
}

int key_hook(int keycode, t_scene *scene)
{
    double rotation_speed = 0.225; // Rotation speed
    double move_speed = 0.225;     // Movement speed (same as rotation)
    double new_x, new_y;
    

    
    if (keycode == 65307) // ESC key
        close_window(scene);
        
    // Rotation controls - Only arrow keys
    else if (keycode == 65361) // Left arrow key - Rotate left
    {
        scene->player_angle -= rotation_speed;
        if (scene->player_angle < 0)
            scene->player_angle += 2 * M_PI;
        render_raycast_view(scene);
    }
    else if (keycode == 65363) // Right arrow key - Rotate right
    {
        scene->player_angle += rotation_speed;
        if (scene->player_angle >= 2 * M_PI)
            scene->player_angle -= 2 * M_PI;
        render_raycast_view(scene);
    }
    
    // WASD Movement controls - Match raycasting coordinate system
    else if (keycode == 119 || keycode == 87) // W key - Move FORWARD in facing direction
    {
        // Use same direction calculation as raycasting: dx=sin(angle), dy=-cos(angle)
        new_x = scene->player_x + sin(scene->player_angle) * move_speed;
        new_y = scene->player_y - cos(scene->player_angle) * move_speed;
        
        if (is_valid_position(scene, new_x, scene->player_y))
            scene->player_x = new_x;
        if (is_valid_position(scene, scene->player_x, new_y))
            scene->player_y = new_y;
            
        render_raycast_view(scene);
    }
    else if (keycode == 115 || keycode == 83) // S key - Move BACKWARD (opposite of forward)
    {
        new_x = scene->player_x - sin(scene->player_angle) * move_speed;
        new_y = scene->player_y + cos(scene->player_angle) * move_speed;
        
        if (is_valid_position(scene, new_x, scene->player_y))
            scene->player_x = new_x;
        if (is_valid_position(scene, scene->player_x, new_y))
            scene->player_y = new_y;
            
        render_raycast_view(scene);
    }
    else if (keycode == 97 || keycode == 65) // A key - Strafe LEFT (perpendicular to forward)
    {
        // Left is perpendicular: rotate forward direction by -90 degrees
        new_x = scene->player_x + sin(scene->player_angle - M_PI/2) * move_speed;
        new_y = scene->player_y - cos(scene->player_angle - M_PI/2) * move_speed;
        
        if (is_valid_position(scene, new_x, scene->player_y))
            scene->player_x = new_x;
        if (is_valid_position(scene, scene->player_x, new_y))
            scene->player_y = new_y;
            
        render_raycast_view(scene);
    }
    else if (keycode == 100 || keycode == 68) // D key - Strafe RIGHT (perpendicular to forward)
    {
        // Right is perpendicular: rotate forward direction by +90 degrees
        new_x = scene->player_x + sin(scene->player_angle + M_PI/2) * move_speed;
        new_y = scene->player_y - cos(scene->player_angle + M_PI/2) * move_speed;
        
        if (is_valid_position(scene, new_x, scene->player_y))
            scene->player_x = new_x;
        if (is_valid_position(scene, scene->player_x, new_y))
            scene->player_y = new_y;
            
        render_raycast_view(scene);
    }

    return (0);
}

void    handle_events(t_scene *scene)
{
    mlx_hook(scene->win_ptr, 17, 1L<<17, close_window, scene);
    mlx_key_hook(scene->win_ptr, key_hook, scene);
}
#include "../../cub3d.h"
#include "../../utils/utils.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI 3.14159265359
#define FOV_DEGREES 30
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

void init_player_raycasting(t_scene *scene)
{
    // Convert grid position to floating point coordinates (center of grid cell)
    scene->player_x = (double)scene->pos_x + 0.5;
    scene->player_y = (double)scene->pos_y + 0.5;
    
    // Set field of view
    scene->fov = FOV_DEGREES * PI / 180.0; // Convert to radians
    
    // Set initial angle based on face direction (standard coordinate system)
    if (scene->face == 'N')
        scene->player_angle = 0;          // 0 degrees North
    else if (scene->face == 'E')
        scene->player_angle = PI / 2;     // 90 degrees East
    else if (scene->face == 'S')
        scene->player_angle = PI;         // 180 degrees SOUTH
    else if (scene->face == 'W')
        scene->player_angle = 3 * PI / 2; // 270 degrees WEST
}

// Check if a position in the map is a wall
int is_wall(t_scene *scene, int map_x, int map_y)
{
    // Check bounds
    if (map_y < 0 || map_x < 0)
        return (1);
    
    // Check if we have a map at this position
    if (!scene->map[map_y] || map_x >= (int)ft_strlen(scene->map[map_y]))
        return (1);
        
    // Check if it's a wall character
    return (scene->map[map_y][map_x] == '1');
}

// DDA algorithm to cast a ray and find wall intersection
typedef struct s_ray
{
    double ray_angle;
    double distance;
    int wall_x;
    int wall_y;
    int wall_side; // 0 = North/South wall, 1 = East/West wall
    int wall_direction; // 0=North, 1=South, 2=East, 3=West
} t_ray;

t_ray cast_ray(t_scene *scene, double ray_angle)
{
    t_ray ray;
    ray.ray_angle = ray_angle;
    
    // Ray starting position
    double ray_x = scene->player_x;
    double ray_y = scene->player_y;
    
    // Ray direction (adjusted for screen coordinates where Y increases downward)
    double ray_dx = sin(ray_angle);  // X component (East/West)
    double ray_dy = -cos(ray_angle); // Y component (North/South, negative because Y increases downward)
    
    // DDA algorithm variables
    int map_x = (int)ray_x;
    int map_y = (int)ray_y;
    
    // Calculate distance to next x and y map grid lines
    double delta_dist_x = fabs(1.0 / ray_dx); //distance to cross one grid on X
    double delta_dist_y = fabs(1.0 / ray_dy);
    
    double side_dist_x, side_dist_y;
    int step_x, step_y;
    
    // Calculate step and initial side_dist
    if (ray_dx < 0)
    {
        step_x = -1;
        side_dist_x = (ray_x - map_x) * delta_dist_x;
    }
    else
    {
        step_x = 1;
        side_dist_x = (map_x + 1.0 - ray_x) * delta_dist_x;
    }
    if (ray_dy < 0)
    {
        step_y = -1;
        side_dist_y = (ray_y - map_y) * delta_dist_y;
    }
    else
    {
        step_y = 1;
        side_dist_y = (map_y + 1.0 - ray_y) * delta_dist_y;
    }
    
    // Perform DDA
    int hit = 0;
    int side; // 0 for NS wall, 1 for EW wall
    
    while (hit == 0)
    {
        // Jump to next map square, either in x-direction, or in y-direction
        if (side_dist_x < side_dist_y)
        {
            side_dist_x += delta_dist_x;
            map_x += step_x;
            side = 0;
        }
        else
        {
            side_dist_y += delta_dist_y;
            map_y += step_y;
            side = 1;
        }
        
        // Check if ray has hit a wall
        if (is_wall(scene, map_x, map_y))
            hit = 1;
    }
    
    // Calculate distance
    double perp_wall_dist;
    if (side == 0)
        perp_wall_dist = (map_x - ray_x + (1 - step_x) / 2) / ray_dx;
    else
        perp_wall_dist = (map_y - ray_y + (1 - step_y) / 2) / ray_dy;
    
    // Store ray information
    ray.distance = perp_wall_dist;
    ray.wall_x = map_x;
    ray.wall_y = map_y;
    ray.wall_side = side;  // 0 means vertical wall, NORTH SOUTH and 1 means horzontal wall, EAST/WEST
    
    // Determine wall direction for texture selection
    // When you face a direction, you see the opposite side of the wall
    if (side == 0) // NS wall (VERTICAL)
    {
        if (step_x > 0)
            ray.wall_direction = 2; // East wall (ray going east, hit east side)
        else
            ray.wall_direction = 3; // West wall (ray going west, hit west side)
    }
    else // EW wall
    {
        if (step_y > 0)
            ray.wall_direction = 1; // South wall (ray going south, hit south side)
        else
            ray.wall_direction = 0; // North wall (ray going north, hit north side)
    }
    
    return (ray);
}

// Fast pixel drawing using image buffer (no flickering!)
void put_pixel_img(t_scene *scene, int x, int y, int color)
{
    int bpp, line_len, endian;
    char *data;
    
    if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT)
        return;
    
    if (!scene->img_ptr)
        return;
    
    data = mlx_get_data_addr(scene->img_ptr, &bpp, &line_len, &endian);
    if (data)
    {
        int offset = y * line_len + x * (bpp / 8);
        *(int*)(data + offset) = color;
    }
}

// Get pixel color from texture image with bounds checking
int get_texture_pixel_safe(void *img_ptr, int tex_x, int tex_y, int tex_size)
{
    char *data;
    int bpp, line_len, endian;
    
    if (!img_ptr || tex_x < 0 || tex_x >= tex_size || tex_y < 0 || tex_y >= tex_size)
        return (0xFFFFFF); // White if invalid
    
    data = mlx_get_data_addr(img_ptr, &bpp, &line_len, &endian);
    if (!data)
        return (0xFFFFFF);
    
    char *pixel = data + (tex_y * line_len + tex_x * (bpp / 8));
    return (*(int*)pixel);
}

// Simple texture sampling
int get_texture_pixel(void *img_ptr, int tex_x, int tex_y, int tex_size)
{
    return get_texture_pixel_safe(img_ptr, tex_x, tex_y, tex_size);
}

// Get fallback color for black pixels based on wall direction
int get_fallback_color(int wall_direction)
{
    if (wall_direction == 0)
        return (0xF0F8FF); // Alice Blue for North (snow)
    else if (wall_direction == 1)
        return (0x1E90FF); // Dodger Blue for South (ocean)
    else if (wall_direction == 2)
        return (0xF4A460); // Sandy Brown for East (sand)
    else if (wall_direction == 3)
        return (0x228B22); // Forest Green for West (forest)
    else
        return (0xFFFFFF); // Default white for invalid direction
}



// Get the appropriate texture based on wall direction
void* get_wall_texture(t_scene *scene, int wall_direction)
{
    if (wall_direction == 0)
        return scene->north_img; // North wall
    else if (wall_direction == 1)
        return scene->south_img; // South wall
    else if (wall_direction == 2)
        return scene->east_img; // East wall
    else if (wall_direction == 3)
        return scene->west_img; // West wall
    else
        return scene->north_img; // Default fallback
}


// Basic wall rendering with textures
void render_wall_column(t_scene *scene, int x, t_ray ray)
{
    // Calculate wall height on screen
    int wall_height = (int)(WIN_HEIGHT / ray.distance);
    if (wall_height > WIN_HEIGHT * 2) wall_height = WIN_HEIGHT * 2; // Clamp very close walls
    
    // Calculate start and end positions
    int wall_start = (WIN_HEIGHT - wall_height) / 2;
    int wall_end = wall_start + wall_height;
    
    // Calculate colors from .cub file
    int ceiling_color = (scene->ceilingcolor[0] << 16) | 
                       (scene->ceilingcolor[1] << 8) | 
                        scene->ceilingcolor[2];
    int floor_color = (scene->floorcolor[0] << 16) | 
                     (scene->floorcolor[1] << 8) | 
                      scene->floorcolor[2];
    
    // Get the correct texture based on wall direction
    void *current_texture = get_wall_texture(scene, ray.wall_direction);
    
    // Simple texture coordinate - just use column position
    int tex_x = x % 64;
        
    // Clamp tex_x to valid range
    if (tex_x < 0) tex_x = 0;
    if (tex_x >= 64) tex_x = 63;
    

    
    // Draw the textured column
    for (int y = 0; y < WIN_HEIGHT; y++)
    {
        if (y < wall_start)
        {
            put_pixel_img(scene, x, y, ceiling_color); // Ceiling
        }
        else if (y < wall_end)
        {
            // Simple texture Y coordinate
            int tex_y = ((y - wall_start) * 64) / (wall_end - wall_start);
            if (tex_y < 0) tex_y = 0;
            if (tex_y >= 64) tex_y = 63;
            
            // Get pixel color from texture
            int color = get_texture_pixel(current_texture, tex_x, tex_y, 64);
            
            // Use fallback colors if texture pixel is black
            if (color == 0x000000)
                color = get_fallback_color(ray.wall_direction);    
            put_pixel_img(scene, x, y, color);
        }
        else
        {
            put_pixel_img(scene, x, y, floor_color); // Floor
        }
    }
}

// Main raycasting function
void render_raycast_view(t_scene *scene)
{
    // Create image buffer if it doesn't exist
    if (!scene->img_ptr)
        scene->img_ptr = mlx_new_image(scene->mlx_ptr, WIN_WIDTH, WIN_HEIGHT);
    if (!scene->img_ptr)
        return ;
    
    // Cast a ray for each column to render full-resolution textures
    int x = 0;
    while(x < WIN_WIDTH)
    {
        // Calculate ray angle for this column
        double camera_x = 2.0 * x / (double)WIN_WIDTH - 1.0; // x-coordinate in camera space
        double ray_angle = scene->player_angle + atan(camera_x * tan(scene->fov / 2.0));
        
        // Cast the ray and render the textured column
        t_ray ray = cast_ray(scene, ray_angle);
        render_wall_column(scene, x, ray);
        x++;
    }
    
    // Display the complete image buffer
    mlx_put_image_to_window(scene->mlx_ptr, scene->win_ptr, scene->img_ptr, 0, 0);
}
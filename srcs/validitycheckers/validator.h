#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "../../cub3d.h"

int    validate_map(t_scene *scene);
int validchars(char **map);
int surroundedbywalls(char **map);
int is_next_to_space(char **map, int y, int x);
int countplayer(char **map);
int is_pos_valid(char **map);
int is_pos_valid_at_position(char **map, int player_x, int player_y);



#endif
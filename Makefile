# Compiler and Flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -g -I mlx

# MiniLibX
MLX_DIR = ./minilibx-linux
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_INC = -I $(MLX_DIR)
MLX_FLAGS = -L $(MLX_DIR) -lmlx -lXext -lX11 -lm

# Source and Object Files
SRCS = main.c \
	./srcs/init_from_cub.c \
	./srcs/save_textures.c \
	./srcs/save_color_map.c \
	./srcs/free_scene.c \
	./srcs/initplayer_pos_face.c \
	./srcs/init_game_env/init_game_env.c \
	./srcs/validitycheckers/validate_map.c \
	./srcs/validitycheckers/is_next_to_space.c \
	./srcs/validitycheckers/valid_chars.c \
	./srcs/validitycheckers/surroundedbywalls.c \
	./srcs/validitycheckers/countplayer.c \
	./srcs/validitycheckers/is_pos_valid.c \
	./srcs/init_game_env/init_mlx.c \
	./srcs/handle_events/handle_events.c \
	./srcs/raycasting/raycasting.c \
	./utils/str_utils.c \
	./utils/get_next_line/get_next_line_utils.c \
	./utils/get_next_line/get_next_line.c \
	./utils/ft_atoi.c ./utils/ft_split.c \
	./utils/free_2darr.c

OBJS = $(SRCS:.c=.o)

# Output Program Name
NAME = cub3D

# Default rule
all: $(NAME)

# Compile the executable
$(NAME): $(OBJS) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME)

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile MiniLibX if needed
$(MLX_LIB):
	make -C $(MLX_DIR)

# Remove object files
clean:
	rm -f $(OBJS)

# Remove object files and executable
fclean: clean
	rm -f $(NAME)

# Rebuild everything from scratch
re: fclean all

# Bonus rule
bonus: $(NAME)

# Phony to prevent conflicts with file names
.PHONY: all clean fclean re bonus

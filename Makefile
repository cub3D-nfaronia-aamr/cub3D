# Program name
NAME = cub3d

# Compiler
CC = cc
CFLAGS = -Wall -Wextra -Werror

# get_next_line
GNL_DIR = get_next_line


GNL_SRC = $(GNL_DIR)/get_next_line.c \
          $(GNL_DIR)/get_next_line_utils.c

# Sources
SRC =	src/main.c\
		src/render/utils.c\
		src/render/error_clean_utils.c\
		src/render/hook.c\
		src/render/move.c\
		src/render/init.c\
		src/render/texture.c\
		src/render/floor_ceiling.c\
		src/render/draw_map.c\
		src/render/raycast.c\
		src/parse/config.c\
		src/parse/map.c\
		src/parse/open_file.c\
		src/parse/parser_file.c\
		src/parse/parser_utils.c\
		src/parse/pcolor_utils1.c\
		src/parse/pcolor_utils2.c\
		src/parse/pcolor.c\
		src/parse/player.c\
		src/parse/texture_utils.c\
		src/parse/texture.c\
		src/parse/validate_walls.c\
		$(GNL_SRC)

# Objects
OBJS = $(SRC:.c=.o)

# Libft
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# MiniLibX (Linux)
MLX_DIR = minilibx-linux
MLX_URL = https://github.com/42Paris/minilibx-linux.git
MLX = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

# Includes
INC = -Ilibft -Iminilibx-linux -Iinclude -I$(GNL_DIR)

# Default rule
all: $(LIBFT) $(MLX) $(NAME)

# Build program
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)

# Compile .c to .o
%.o: %.c include/cub3d.h | $(MLX_DIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

# Libft compilation
$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

# MLX download (only if the folder is missing)
$(MLX_DIR):
	git clone --depth 1 $(MLX_URL) $(MLX_DIR)

# MLX compilation
$(MLX): | $(MLX_DIR)
	$(MAKE) -C $(MLX_DIR)

# Clean object files
clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean
	if [ -d $(MLX_DIR) ]; then $(MAKE) -C $(MLX_DIR) clean; fi

# Full clean (also removes the downloaded MiniLibX)
fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -rf $(MLX_DIR)

# Recompile
re: fclean all

.PHONY: all clean fclean re

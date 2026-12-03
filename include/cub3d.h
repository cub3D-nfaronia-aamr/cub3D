/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamr <aamr@student.42amman.com>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 14:18:24 by nfaronia          #+#    #+#             */
/*   Updated: 2026/11/21 15:03:39 by nfaronia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../minilibx-linux/mlx.h"
# include "../libft/libft.h"
# include "../get_next_line/get_next_line.h"

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <math.h>
# include <sys/time.h>
# include <string.h>

# define WIDTH    1000
# define HEIGHT   800
# define ESC      65307
# define W        119
# define A        97
# define S        115
# define D        100
# define LEFT     65361
# define RIGHT    65363
# define UP       65362
# define DOWN     65364
# define RADIUS   0.15
# define MOVE     0.05
# define ROTATION 0.05

# define PI 3.14159265358979323846
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define MOVE_STEP 0.2
# define FOV_PLANE 0.66

# define COL_NORTH 0xFF0000
# define COL_SOUTH 0x0000FF
# define COL_EAST 0x00FF00
# define COL_WEST 0xFFFF00
# define ROT_STEP 0.17453292519943295

typedef struct s_player
{
	double	x;
	double	y;
	double	xd;
	double	yd;
	double	angle;
}	t_player;

typedef struct s_map
{
	char		**map_data;
	int			map_width;
	int			map_height;
	t_player	player;
}	t_map;

/*
** One ray, cast for one screen column.
** dir: ray direction        delta: ray length to cross one grid cell (x / y)
** side_x/side_y: ray length to the next vertical / horizontal grid line
** map: current grid cell    step: +1 or -1 on each axis
** side: 0 = hit a vertical grid line, 1 = a horizontal one
** hit: 1 if a wall was found    perp: perpendicular distance to the wall
*/
typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	double	perp;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	int		hit;
}	t_ray;

typedef struct s_color
{
	int	r;
	int	g;
	int	b;
}	t_color;

typedef struct s_config
{
	char	*no;
	char	*so;
	char	*we;
	char	*ea;
	t_color	floor;
	t_color	ceiling;
}	t_config;

typedef struct s_texture
{
	void	*img;
	char	*addr;
	int		width;
	int		height;
	int		bpp;
	int		stride;
}	t_texture;

typedef struct s_mlx
{
	void	*mlx;
	void	*win;
	void	*img;

	char	*addr;
	int		bits_per_pixel;
	int		size_line;
	int		endian;
	t_texture	textures[4];
}	t_mlx;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_data
{
	t_config	config;
	t_map		map;
	t_mlx		mlx;
	t_keys		keys;
}	t_data;

//init.c
int		init_win(t_mlx *mlx, t_config *config);

//render/texture.c
int		load_textures(t_mlx *mlx, t_config *config);
void	free_textures(t_mlx *mlx);
int		texture_color(t_data *data, t_ray *ray, double v, int fallback);

//hook.c
int		key_hook(int keycode, void *param);
int		expose_hook(void *param);

//utils.c
void	error(char *str);
void	clean_exit(t_mlx *game);
int		close_window(void *param);
void	my_mlx_pixel_put(t_mlx *image, int x, int y, int color);

//error_clean_utils.c
void	error_msg(char *msg);

//parse
//config.c
void	init_config(t_config *config);
void	free_config(t_config *config);
int		not_empty_config(t_config *config);

//map.c
void	init_map(t_map *map);
void	free_map(t_map *map);
char	*map_data(t_map *map, char *line, int num_line);
int		allocate_map(t_map *map, int num_line);
int		allow_char_map(char *line);

//open_file.c
int		open_file(t_map *map, t_config *config, t_player *player, char *argv);

//parser_file.c
int		count_map_line(int fd);
int		parse_file(t_map *map, t_config *config, int fd);
int		is_empty_line(char *line);
int		is_direction_line(char *line);
int		is_color_line(char *line);
void	skip_spaces(char *line, int *i);
int		fail_line(char *line);

//pcolor.c
int		pcolor(t_config *config, char *line, int *i);
int		rgb_data(t_config *config, char **numbers, char type);
void	free_split(char **str);
int		split_count(char **str);
char	**remove_spaces(char **numbers);
char	*get_color_line(char *line, int *i);

//player.c
int		validate_player(t_map *map, t_player *player);

//texture.c
int		texture(t_config *config, char *line, int *i);
int		correct_path(char *path);

//validate_walls.c
int		validate_walls(t_map *map);


//draw_map.c
void	draw_map(t_data *data);

//floor_ceiling.c
int		floor_ceiling_color(t_config *config, int y);

//raycast.c
void	render_3d(t_data *data);

#endif

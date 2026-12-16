/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamr <aamr@student.42amman.com>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 21:36:14 by aamr              #+#    #+#             */
/*   Updated: 2026/12/16 21:36:14 by aamr             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	free_textures(t_mlx *mlx)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (mlx->textures[i].img)
			mlx_destroy_image(mlx->mlx, mlx->textures[i].img);
		ft_bzero(&mlx->textures[i], sizeof(t_texture));
		i++;
	}
}

static int	load_texture(void *mlx, t_texture *tex, char *path)
{
	int	endian;

	if (!path)
		return (0);
	tex->img = mlx_xpm_file_to_image(mlx, path, &tex->width, &tex->height);
	if (!tex->img || tex->width <= 0 || tex->height <= 0)
		return (0);
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp, &tex->stride, &endian);
	return (tex->addr != NULL && tex->bpp == 32);
}

/* Texture order: north, south, west, east wall faces. */
int	load_textures(t_mlx *mlx, t_config *config)
{
	if (!load_texture(mlx->mlx, &mlx->textures[0], config->no)
		|| !load_texture(mlx->mlx, &mlx->textures[1], config->so)
		|| !load_texture(mlx->mlx, &mlx->textures[2], config->we)
		|| !load_texture(mlx->mlx, &mlx->textures[3], config->ea))
	{
		ft_putstr_fd("Error\nFailed to load wall texture XPM\n", 2);
		free_textures(mlx);
		return (0);
	}
	return (1);
}

static t_texture	*wall_texture(t_mlx *mlx, t_ray *ray)
{
	if (ray->side == 0 && ray->dir_x > 0)
		return (&mlx->textures[2]);
	if (ray->side == 0)
		return (&mlx->textures[3]);
	if (ray->dir_y > 0)
		return (&mlx->textures[0]);
	return (&mlx->textures[1]);
}

/* v is the vertical position in the full, unclipped wall column (0 to 1). */
int	texture_color(t_data *data, t_ray *ray, double v, int fallback)
{
	t_texture	*tex;
	double		wall;
	int			x;
	int			y;

	tex = wall_texture(&data->mlx, ray);
	if (!tex->img)
		return (fallback);
	wall = data->map.player.x + ray->perp * ray->dir_x;
	if (ray->side == 0)
		wall = data->map.player.y + ray->perp * ray->dir_y;
	x = (int)((wall - floor(wall)) * tex->width);
	if ((ray->side == 0 && ray->dir_x > 0)
		|| (ray->side == 1 && ray->dir_y < 0))
		x = tex->width - x - 1;
	y = (int)(v * tex->height);
	if (y < 0)
		y = 0;
	if (y >= tex->height)
		y = tex->height - 1;
	return (*(unsigned int *)(tex->addr + y * tex->stride + x * 4));
}

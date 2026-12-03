/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nfaronia <nfaronia@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 14:18:02 by nfaronia          #+#    #+#             */
/*   Updated: 2026/11/21 14:57:42 by nfaronia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		error_msg("Usage: ./cub3d map.cub");
		return (1);
	}
	ft_bzero(&data, sizeof(t_data));
	if (!open_file(&data.map, &data.config, &data.map.player, argv[1]))
		return (1);
	if (init_win(&data.mlx, &data.config))
	{
		error_msg("Failed to initialize graphics");
		free_map(&data.map);
		free_config(&data.config);
		return (1);
	}
	draw_map(&data);
	mlx_expose_hook(data.mlx.win, expose_hook, &data.mlx);
	mlx_hook(data.mlx.win, 2, 1L << 0, key_hook, &data);
	mlx_hook(data.mlx.win, 17, 0, close_window, &data.mlx);
	mlx_loop(data.mlx.mlx);
	return (0);
}

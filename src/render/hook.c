/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamr <aamr@student.42amman.com>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 21:35:08 by aamr              #+#    #+#             */
/*   Updated: 2026/12/16 21:35:08 by aamr             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	key_hook(int keycode, void *param)
{
	if (keycode == ESC)
		clean_exit((t_data *)param);
	move_player((t_data *)param, keycode);
	draw_map((t_data *)param);
	return (0);
}

int	expose_hook(void *param)
{
	t_mlx	*game;

	game = (t_mlx *)param;
	if (!game)
		return (0);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}

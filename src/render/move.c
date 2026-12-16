/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamr <aamr@student.42amman.com>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 21:35:08 by aamr              #+#    #+#             */
/*   Updated: 2026/12/16 21:35:08 by aamr             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	is_floor(t_data *data, double x, double y)
{
	int	map_x;
	int	map_y;

	if (x < 0 || y < 0)
		return (0);
	map_x = (int)x;
	map_y = (int)y;
	if (map_x >= data->map.map_width || map_y >= data->map.map_height)
		return (0);
	if (map_x >= (int)ft_strlen(data->map.map_data[map_y]))
		return (0);
	return (data->map.map_data[map_y][map_x] == '0');
}

/* The player is a small square of size 2 * RADIUS: all 4 corners must fit. */
static int	can_move_to(t_data *data, double x, double y)
{
	return (is_floor(data, x - RADIUS, y - RADIUS)
		&& is_floor(data, x + RADIUS, y - RADIUS)
		&& is_floor(data, x - RADIUS, y + RADIUS)
		&& is_floor(data, x + RADIUS, y + RADIUS));
}

/* x and y are tested separately so the player slides along walls. */
static void	try_move(t_data *data, double dx, double dy)
{
	t_player	*p;

	p = &data->map.player;
	if (can_move_to(data, p->x + dx, p->y))
		p->x += dx;
	if (can_move_to(data, p->x, p->y + dy))
		p->y += dy;
}

/*
** angle is in radians, screen space (y points down):
** 0 = right (E), PI/2 = down (S), PI = left (W), 3PI/2 = up (N).
** Negative delta turns left (counter-clockwise on screen).
*/
static void	rotate_player(t_player *player, double delta)
{
	player->angle = fmod(player->angle + delta, 2 * PI);
	if (player->angle < 0)
		player->angle += 2 * PI;
	player->xd = cos(player->angle);
	player->yd = sin(player->angle);
}

/* W/S: forward/back. A/D: strafe left/right. Arrows: look left/right. */
void	move_player(t_data *data, int keycode)
{
	t_player	*p;

	p = &data->map.player;
	if (keycode == KEY_W)
		try_move(data, p->xd * MOVE_STEP, p->yd * MOVE_STEP);
	else if (keycode == KEY_S)
		try_move(data, -p->xd * MOVE_STEP, -p->yd * MOVE_STEP);
	else if (keycode == KEY_A)
		try_move(data, p->yd * MOVE_STEP, -p->xd * MOVE_STEP);
	else if (keycode == KEY_D)
		try_move(data, -p->yd * MOVE_STEP, p->xd * MOVE_STEP);
	else if (keycode == LEFT)
		rotate_player(p, -ROT_STEP);
	else if (keycode == RIGHT)
		rotate_player(p, ROT_STEP);
}

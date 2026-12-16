/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_ceiling.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamr <aamr@student.42amman.com>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 21:34:50 by aamr              #+#    #+#             */
/*   Updated: 2026/12/16 21:34:51 by aamr             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	floor_ceiling_color(t_config *config, int y)
{
	t_color	color;

	if (y < HEIGHT / 2)
		color = config->ceiling;
	else
		color = config->floor;
	return ((color.r << 16) | (color.g << 8) | color.b);
}

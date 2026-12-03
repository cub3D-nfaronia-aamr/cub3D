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

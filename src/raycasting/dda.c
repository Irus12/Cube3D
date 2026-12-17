/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:35:39 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/15 16:56:34 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cube.h"

static void	setup_values(t_dda *dda, t_point pos)
{
	dda->map_x = (int) pos.x;// * WORLD_TO_MAP_FACTOR;
	dda->map_y = (int) pos.y;// * WORLD_TO_MAP_FACTOR;

	if (dda->ray_dir.x == 0)
		dda->delta_dist.x =  1e30;
	else
		dda->delta_dist.x = fabs(1 / dda->ray_dir.x);
	
	if (dda->ray_dir.y == 0)
		dda->delta_dist.y =  1e30;
	else
		dda->delta_dist.y = fabs(1 / dda->ray_dir.y);
}

static t_point init_dda(t_dda *dda, t_point pos)
{
	setup_values(dda, pos);
	t_point	map = new_point(dda->map_x, dda->map_y);
	t_point	step;

	if (dda->ray_dir.x < 0)
	{
		step.x = -1;
		dda->side_dist.x = (pos.x - map.x) * dda->delta_dist.x;
	}
	else
	{
		step.x = 1;
		dda->side_dist.x = (map.x + 1.0 - pos.x) * dda->delta_dist.x;
	}
	if (dda->ray_dir.y < 0)
	{
		step.y = -1;
		dda->side_dist.y = (pos.y - map.y) * dda->delta_dist.y;
	}
	else
	{
		step.y = 1;
		dda->side_dist.y = (map.y + 1.0 - pos.y) * dda->delta_dist.y;
	}
	return (step);
}

t_ray	dda(t_point player_pos, t_point ray_dir, char **map)
{
	//t_point	step;
	int		side;
	t_dda	dda;
	dda.delta_dist.x = 0;
	dda.delta_dist.y = 0;

	side = 0;
	dda.ray_dir = ray_dir;
	dda.step = init_dda(&dda, to_map_scale(player_pos));
	while (map[dda.map_y][dda.map_x] != '1')
	{
		if (dda.side_dist.x < dda.side_dist.y)
		{
		dda.side_dist.x += dda.delta_dist.x;
		dda.map_x += dda.step.x;
		side = 0;
		}
		else
		{
		dda.side_dist.y += dda.delta_dist.y;
		dda.map_y += dda.step.y;
		side = 1;
		}
	}
	return (build_ray(dda, to_map_scale(player_pos), side));
}

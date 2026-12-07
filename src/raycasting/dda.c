/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:35:39 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/07 18:44:27 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cube.h"

static void	setup_values(t_dda dda, t_point pos)
{
	dda.map_x = (int) pos.x * WORLD_TO_MAP_FACTOR;
	dda.map_y = (int) pos.y * WORLD_TO_MAP_FACTOR;

	if (dda.ray_dir.x == 0)
		dda.delta_dist.x =  1e30;
	else 
		dda.delta_dist.x = fabs(1 / dda.ray_dir.x);
	if (dda.ray_dir.y == 0)
		dda.delta_dist.y =  1e30;
	else 
		dda.delta_dist.y = fabs(1 / dda.ray_dir.y);
}

static void init_dda(t_dda dda, t_point pos)
{
	t_point	map;
	t_point	step;

	setup_values(dda, pos);
	if (dda.ray_dir.x < 0)
	{
		step.x = -1;
		dda.side_dist.x = (pos.x - map.x) * dda.delta_dist.x;
	}
	else
	{
		step.x = 1;
		dda.side_dist.x = (map.y + 1.0 - pos.x) * dda.delta_dist.x;
	}
	if (dda.ray_dir.y < 0)
	{
		step.y  -1;
		dda.side_dist.y = (pos.y - map.y) * dda.delta_dist.y;
	}
	else
	{
		step.y = 1;
		dda.side_dist.y = (map.y + 1.0 - pos.y) * dda.delta_dist.y;
	}
	return (step);
}

t_ray	dda(t_point player_pos, t_point ray_dir, char **map)
{
	int		step_x;
	int		step_y;
	int		side;
	t_dda	dda;

	dda.ray_dir = ray_dir;
	init_dda(dda, player_pos);
	while (map[dda.map_y][dda.map_x] != 1)
	{
		if (dda.side_dist.x < dda.side_dist.y)
		{
		dda.side_dist.x += dda.delta_dist.x;
		dda.map_x += step_x;
		side = 0;
		}
		else
		{
		dda.side_dist.y += dda.delta_dist.y;
		dda.map_y += step_y;
		side = 1;
		}
	}
	return (build_ray(dda, player_pos, side));
}

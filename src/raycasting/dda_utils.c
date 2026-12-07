/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:29:50 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/07 18:40:14 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

static t_point	collision_pos(t_dda dda, t_point pos, int side)
{
	double	dist;

	if (side == 0)
		dist = dda.side_dist.x - dda.side_dist.y;
	else
		dist = dda.side_dist.y - dda.side_dist.x;
	return (new_point(pos.x + dda.ray_dir.x * dist,
			pos.y + dda.ray_dir.y * dist));
}

static int	set_side(t_dda dda, int side)
{
	if (side == 0)
	{
		if (dda.step_x > 0)
			return (WEST);
		else
			return (EAST);
	}
	if (dda.step_y > 0)
		return (NORTH);
	else
		return (SOUTH);
}

t_ray	build_ray(t_dda dda, t_point player_pos, int side)
{
	t_ray	ray;

	ray.hit = collision_pos(dda, player_pos, side);
	ray.side = set_side(dda, side);
	if (side == 0)
	{
		ray.length = dda.side_dist.x - dda.delta_dist.x;
		ray.wall_pos = ingame_to_map_position(player_pos).y
			+ ray.length * dda.ray_dir.y;
	}
	else
	{
		ray.length = dda.side_dist.y - dda.delta_dist.y;
		ray.wall_pos = ingame_to_map_position(player_pos).x
			+ ray.length * dda.ray_dir.x;
	}
	ray.wall_pos -= floor(ray.wall_pos);
	return (ray);
}

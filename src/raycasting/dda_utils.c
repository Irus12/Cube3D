/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:29:50 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/14 17:53:12 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

static t_point	collision_pos(t_dda dda, t_point pos, double length)
{
	return (new_point(pos.x + dda.ray_dir.x * length,
			pos.y + dda.ray_dir.y * length));
}

static int	set_side(t_dda dda, int side)
{
	if (side == 0)
	{
		if (dda.step.x > 0)
			return (WEST);
		return (EAST);
	}
	if (dda.step.y > 0)
		return (NORTH);
	return (SOUTH);
}

t_ray	build_ray(t_dda dda, t_point player_pos, int side)
{
	t_ray	ray;

	if (side == 0)
	{
		ray.length = dda.side_dist.x - dda.delta_dist.x;
		ray.wall_pos = player_pos.y + ray.length * dda.ray_dir.y;
	}
	else
	{
		ray.length = dda.side_dist.y - dda.delta_dist.y;
		ray.wall_pos = player_pos.x + ray.length * dda.ray_dir.x;
	}
	ray.hit = collision_pos(dda, player_pos, ray.length);
	ray.side = set_side(dda, side);
	ray.wall_pos -= floor(ray.wall_pos);
	return (ray);
}

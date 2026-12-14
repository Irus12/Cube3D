/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:35:02 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/14 16:49:00 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cube.h"

double	absv(double i)
{
	if (i < 0)
		return (-i);
	return (i);
}

t_point new_point(double x, double y)
{
	t_point out;
	out.x = x;
	out.y = y;
	return (out);
}

/**
 * @brief Takes an ingame coordinate and returns it's equivalant position in the t_map array
 * 
 */
t_point	ingame_to_map_position(t_point point)
{
	int x;
	int y;

	x = point.x * WORLD_TO_MAP_FACTOR;
	y = point.y * WORLD_TO_MAP_FACTOR;
	return (new_point(x,y));
}

t_point	to_engine_scale(t_point p)
{
	return (new_point(p.x * WORLD_TO_MAP_FACTOR, p.y * MAP_TO_WORLD_FACTOR));

}

t_point	to_map_scale(t_point p)
{
	return (new_point(p.x * WORLD_TO_MAP_FACTOR, p.y * WORLD_TO_MAP_FACTOR));
}

t_point	pts_floor(t_point p)
{
	return	new_point((int) p.x, (int) p.y);
}


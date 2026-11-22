/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zone_checker.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:07:45 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/18 15:56:54 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

/**
 * @brief receives a ingame coordinate and will returns
 * it's equivalant char value in the t_map array.
 * 
 */
char	map_zone_check(t_point point, t_map *map)
{
	t_point map_coord;
	
	map_coord = ingame_to_map_position(point);
	return (map->map[(int)map_coord.y][(int)map_coord.x]);
}

int pos_is_wall(t_point point, t_map *map)
{
	t_point pos;
	pos = ingame_to_map_position(point);
	if (map_zone_check(pos, map) == '1')
		return (1);
	return (0);
}


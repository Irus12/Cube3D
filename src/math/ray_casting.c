/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 01:16:03 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/22 07:37:47 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

void	init_rays(t_game *gamestate)
{
	t_point	player_pos;
	t_point	player_dir;
	t_ray *rays;

	rays = malloc(sizeof(t_ray) * RAYS_NBR + 1);
	player_pos = gamestate->player.position;
	player_dir = gamestate->player.direction;
	
}

void	launch_rays(t_game *gamestate, t_ray *rays)
{

}

void	update_rays(t_game *gamestate)
{
	
}

void	dda();

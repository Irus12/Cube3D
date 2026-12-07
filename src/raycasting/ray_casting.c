/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 01:16:03 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/07 19:08:42 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

void draw_wall(t_ray *rays)
{
	
}

void raycasting(t_game *gamestate)
{
	t_player ply;
	t_ray	*rays;
	int		i;
	double		angle_shift;
	double		newX;
	double		newY;

	ply = gamestate->player;
	rays = malloc(sizeof(t_ray) * RAYS_NBR + 1);
	i = 0;
	angle_shift = (M_PI / 3) /  RAYS_NBR;
	int r = 100;
	//remplie le tableau de ray et le passe à draw_wall
	while(i < RAYS_NBR)
	{
		newX = (ply.position.x + (r * cos(ply.angle + angle_shift * i)));
		newY = (ply.position.y + (r * sin(ply.angle + angle_shift * i)));
		rays[i] = dda(ply.position, new_point(newX, newY), gamestate->map.map);
		i++;
	}
	draw_wall(rays);
	free(rays);
}

/**
 * @brief 
 * 
 * @param p1 
 * @param p2 
 * @return t_point 
 */
t_point	hit_wall_pos(t_point p1, t_point p2)
{
	double dx = p1.x;
	double dy = p1.y;

	double delt_x = p2.x - p1.x;
	double delt_y = p2.y - p1.y;
	
	double steps;
	if (fabs(delt_x) > fabs(delt_y))
		steps = fabs(delt_x);
	else
		steps = fabs(delt_y);

	double inc_x = delt_x / steps;
	double inc_y = delt_y / steps;

	while (collision_test(new_point(dx,dy)) == 0)
	{
		dx += inc_x;
 		dy += inc_y;
	}
	// EXTRAIRE NORTH WEST SOUTH EAST ET PUIS CA COUPE QUOI DU CARRé POUR LES TEXTURES
	return (new_point(dx, dy));
}

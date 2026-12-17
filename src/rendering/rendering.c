/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:50:07 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/17 16:44:25 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cube.h"

//TODO REMOVE
void one_ray_test(t_data *data)
{
	t_game *gamestate = data->game;
	t_point start = gamestate->player.position;
	t_point end = hit_wall_pos(start, gamestate->player.direction);
	printf("END : %d %d",(int) end.x,(int) end.y);
	draw_circle(data, end, 3, 0xFF0000);
}

void multiple_ray_test(t_data *data, t_ray *rays)
{
	int i = 0;
	
	
	while (i < RAYS_NBR)
	{
		t_point p = new_point(rays[i].hit.x * 100,rays[i].hit.y * 100);
		if (i == 0 || i == RAYS_NBR - 1)
			draw_line(data, data->game->player.position, p,  0xFF00F0);
		draw_circle(data, p, 1, 0xFF00F0);
		i++;
	}
}

/**
 * @brief render the player with it's direction vector
 * 
 * @param data data relative to the game simulation parameters and MLX.
 */
void	render_player(t_data *data)
{
	t_player *player;

	player = &data->game->player;
	draw_circle(data, player->position, 6, 0xFFFFFF);
	draw_line(data, player->position, player->direction, 0xFFFF);
	draw_circle(data, player->direction, 3, 0xFF0000);
}
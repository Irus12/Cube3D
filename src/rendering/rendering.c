/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:50:07 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/23 16:46:45 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cube.h"

void one_ray_test(t_data *data)
{
	t_game *gamestate = data->game;
	t_point start = gamestate->player.position;
	t_point end = hit_wall_pos(start, gamestate->player.direction);
	printf("END : %d %d",(int) end.x,(int) end.y);
	draw_circle(data, end, 3, 0xFF0000);
	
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
	draw_line(data, player->position, player->direction);
	draw_circle(data, player->direction, 3, 0xFF0000);
	one_ray_test(data);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_behavior.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:53:51 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/19 03:21:08 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cube.h"

static void debug_player(t_game *gamestate)
{
	printf("[X=%d,Y=%d] ",(int)gamestate->player.position.x, (int)gamestate->player.position.y);
	printf(" in map [X=%d,Y=%d] ",(int) ingame_to_map_position(gamestate->player.position).x, (int)ingame_to_map_position(gamestate->player.position).y);
	printf("w=%d a=%d s=%d d=%d l=%d r=%d\n",
	gamestate->keys.key_w, gamestate->keys.key_a, gamestate->keys.key_s,
	gamestate->keys.key_d, gamestate->keys.key_left_arrow, gamestate->keys.key_right_arrow);
}

void	update_player(t_game *gamestate)
{
	player_mouvement_handler(gamestate);
	player_recalulate_dir(&gamestate->player);
	debug_player(gamestate);
}
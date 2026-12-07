/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_mouvement.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 20:06:45 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/23 15:53:57 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <include/cube.h>

/**
 * @brief check if the player can go through this position or not
 * (TODO only does wall but mayber later closed doors and entity etc..)
 * 
 * @param pos 
 * @param map 
 * @return int 
 */
int collision_check(t_point pos, t_map *map)
{
	return (pos_is_wall(pos, map));
}

int collision_test(t_point pos)
{
	char	*rows[] = {
	"111111",
	"100001",
	"101001",
	"100001",
	"111111",
	NULL
};
	t_point		cell;
	int			x;
	int			y;

	cell = ingame_to_map_position(pos);
	if (cell.x < 0 || cell.y < 0)
		return (1);
	x = (int)cell.x;
	y = (int)cell.y;
	if (y >= 5 || x >= (int)ft_strlen(rows[y]))
		return (1);
	return (rows[y][x] == '1');
}

double get_shift(t_key keys)
{
	double	angle_shift;

	angle_shift = 0;
	if(keys.key_w && keys.key_a)
		angle_shift += -M_PI * 0.25;
	else if(keys.key_w && keys.key_d)
		angle_shift += +M_PI * 0.25;
	else if(keys.key_s && keys.key_a)
		angle_shift += -M_PI * 0.75;
	else if(keys.key_s && keys.key_d)
		angle_shift += M_PI * 0.75;
	else if (keys.key_s)
		angle_shift +=  -M_PI;
	else if (keys.key_a)
		angle_shift += -M_PI * 0.5;
	else if (keys.key_d)
		angle_shift += +M_PI * 0.5;
		
	return angle_shift;
}
/**
 * @brief make as such that the movement controls are relative to the player
 * and not relative to the window frame
 * 
 * We apply a angle shift to assure the movement is relative to the player,
 * for example if we press A, we take the player's angle and substract -90 degrees to it
 * 
 * @param player 
 * @param keycode 
 */
//TODO ADDITON DE VECTEUR ET PLUSIEURS TOUCHES EN MEME TEMPS
void player_mouvement_handler(t_game *gamestate)
{
	double	angle_shift;
	t_key keys = gamestate->keys;
	t_player *player = &gamestate->player;

	angle_shift = 0;

	angle_shift = get_shift(keys);

	if (keys.key_left_arrow)
		gamestate->player.angle -= gamestate->player.rot_speed;
	else if (keys.key_right_arrow)
		gamestate->player.angle += gamestate->player.rot_speed;
	
	if (angle_shift == 0 && keys.key_w == 0)
		return ;
	double dx = (player->position.x + (player->speed * cos(player->angle + angle_shift)));
	double dy = (player->position.y + (player->speed * sin(player->angle + angle_shift)));

	//if (collision_check(new_point(dx, dy), &gamestate->map) == 0)
	//	gamestate->player.position = new_point(dx, dy);
	if (collision_test(new_point(dx,dy)) == 0 )
		gamestate->player.position = new_point(dx, dy);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:50:34 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/12 17:59:04 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

/**
 * @brief TODO
 * 
 * @param keycode 
 * @param keys 
 * @return int 
 */
int	key_press(int keycode, t_key *keys)
{
	if (keycode == KEY_W)
		keys->key_w = 1;
	if (keycode == KEY_A)
		keys->key_a = 1;
	if (keycode == KEY_S)
		keys->key_s = 1;
	if (keycode == KEY_D)
		keys->key_d = 1;
	if (keycode == KEY_LEFT_ARR)
		keys->key_left_arrow = 1;
	if (keycode == KEY_RIGHT_ARR)
		keys->key_right_arrow = 1;
	return (0);
}
/**
 * @brief TODO
 * 
 * @param keycode 
 * @param keys 
 * @return int 
 */
int	key_release(int keycode, t_key *keys)
{
	if (keycode == KEY_W)
		keys->key_w = 0;
	if (keycode == KEY_A)
		keys->key_a = 0;
	if (keycode == KEY_S)
		keys->key_s = 0;
	if (keycode == KEY_D)
		keys->key_d = 0;
	if (keycode == KEY_LEFT_ARR)
		keys->key_left_arrow = 0;
	if (keycode == KEY_RIGHT_ARR)
		keys->key_right_arrow = 0;
	return (0);
}
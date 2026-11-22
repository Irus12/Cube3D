/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 16:15:45 by nschilli          #+#    #+#             */
/*   Updated: 2026/11/19 00:43:54 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

int	close_window(t_data *d)
{
	mlx_destroy_image(d->mlx, d->img);
	mlx_destroy_window(d->mlx, d->win);
	mlx_destroy_display(d->mlx);
	free(d->mlx);
	exit(0);
	return (0);
}

void	game_launch(t_data data)
{
	mlx_hook(data.win, 2, 1L << 0, key_press, &data.game->keys);
	mlx_hook(data.win, 3, 1L << 1, key_release, &data.game->keys);

	mlx_hook(data.win, 17, 0, close_window, &data);

	mlx_loop_hook(data.mlx, game_loop, &data);
	mlx_loop(data.mlx);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 01:16:03 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/15 17:03:03 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

#define BLUE 0x0000FF
#define SKY_COLOR 0x87CEEB
#define FLOOR_COLOR 0x444444

void draw_wall(t_data *data, t_ray *rays)
{
    int     i;
    int     x;
    int     col_w;
    int     wall_h;
    int     start;
    int     end;
    double  dist;
    double  ray_angle;

    col_w = WIDTH / RAYS_NBR;
    if (col_w < 1)
        col_w = 1;
    i = 0;
    while (i < RAYS_NBR)
    {
        ray_angle = (i * (M_PI / 3) / RAYS_NBR) - (M_PI / 6);
        dist = rays[i].length * cos(ray_angle);
        if (dist < 0.0001)
            dist = 0.0001;
        wall_h = (int)(HEIGHT / dist);
        start = (HEIGHT - wall_h) / 2;
        end = start + wall_h;
        if (start < 0)
            start = 0;
        if (end > HEIGHT)
            end = HEIGHT;
        x = i * col_w;
        while (x < (i + 1) * col_w)
        {
            draw_line(data, new_point(x, 0), new_point(x, start), SKY_COLOR);
            draw_line(data, new_point(x, start), new_point(x, end), BLUE);
            draw_line(data, new_point(x, end), new_point(x, HEIGHT - 1), FLOOR_COLOR);
            x++;
        }
        i++;
    }
}

int	raycasting(t_game *gamestate, t_data *data)
{
	t_player	ply;
	t_ray		*rays;
	int			i;
	double		angle_shift;
	//double		newX;
	//double		newY;
	char	*rows[] = {
	"111111",
	"100001",
	"101001",
	"100001",
	"111111",
	NULL
};
	gamestate->map.map = rows;

	ply = gamestate->player;
	rays = malloc(sizeof(t_ray) * RAYS_NBR);
	if (!rays)
		return (-1);
	i = 0;
	angle_shift = (M_PI / 3) /  RAYS_NBR;
	//int r = 100;
	while(i < RAYS_NBR)
	{
	double ray_angle = ply.angle - (M_PI / 6) + angle_shift * i;

	//newX = ply.position.x + (r * cos(ray_angle));
	//newY = ply.position.y + (r * sin(ray_angle));
	//rays[i] = dda(ply.position, new_point(newX, newY), gamestate->map.map);
	rays[i] = dda(ply.position, new_point(cos(ray_angle), sin(ray_angle)), gamestate->map.map);
	i++;
	}
	draw_wall(data, rays);
	multiple_ray_test(data, rays);
	free(rays);
	return (0);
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

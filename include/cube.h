/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nschilli <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:22:06 by nschilli          #+#    #+#             */
/*   Updated: 2026/12/17 16:38:43 by nschilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <math.h>
# include <stdlib.h>
# include <string.h>
# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <minilibx-linux/mlx.h>
# include "libft_merged/include/libft.h"

# define WIDTH		1000
# define HEIGHT		750

#define KEY_ESC	65307
#define KEY_W	119
#define KEY_A	97
#define KEY_S	115
#define KEY_D	100
#define KEY_LEFT_ARR	65361
#define KEY_RIGHT_ARR	65363

# define MAP_TO_WORLD_FACTOR	100.0
# define WORLD_TO_MAP_FACTOR	(1.0 / MAP_TO_WORLD_FACTOR)

# define NORTH		0
# define SOUTH		1
# define WEST		2
# define EAST		3

# define RAYS_NBR	200
# define VERTICAL_LINE	300

typedef struct s_point
{
	double	x;
	double	y;
}	t_point;

/**
 * @brief Handles the transmission of the keyboard inputs
 * to the game state waiting to be updated.
 * The values are set to 1 if the key is pressed otherwise it's 0.
 * This struct is used so the player can use multiples keys at once.
 */
typedef struct s_keys
{
	int	key_w;
	int	key_a;
	int	key_s;
	int	key_d;
	int	key_left_arrow;
	int	key_right_arrow;
}	t_key;

/*
structure relative to the color of the sky and ground
*/
typedef struct s_color_data
{
	int	sky[3];
	int	floor[3];
}	t_color_data;

/*
on doit afficher la texture pixel par pixel et c'est toujours un version downscale qui est affiché car 
la texture ingame s'agrandit/rétrécit comparé à la "vrai" image.
c’est une règle de trois pour le choix (en coordonée) du pixel qu'on séléctionne dans la vrai image 
et qu'on décide d'afficher
*/
typedef struct s_texture
{
	char	*path;
	void	*img;
	char	*addr;
	int		width;
	int		height;
	int		bpp;
	int		line_len;
	int		endian;
}	t_texture;

/*
représente une map avec son array logique qui représente le monde explorable
player en position (x ; y) (0.1 ; 1.5) -> map (0 ; 1) -> map[y][x] map[1][0]
*/
typedef struct s_map
{
	t_texture		textures[4]; ///changed
	t_color_data	colors;
	char			**map;
	char			*path;
	int				height;
	int				width;
}	t_map;

typedef struct s_player
{
	t_point		position;
	t_point		direction;
	double		angle;
	double		speed;
	double		rot_speed;
	char		spawn;
}	t_player;

typedef struct s_game
{
	t_map		map;
	t_player	player;
	t_key		keys;
}	t_game;

/**
 * @brief Struct used to store data relative
 * to the current game simulation, the screen's render and minilibx's window
 */
typedef struct s_data
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	t_game	*game;
}	t_data;

typedef struct s_ray
{
	t_point	hit;
	int		side;
	double	length;
	double	wall_pos;
}	t_ray;

typedef struct s_dda
{
	t_point	ray_dir;
	t_point	delta_dist;
	t_point	side_dist;
	t_point	step;
	int		map_x;
	int		map_y;
}	t_dda;

/* TODO REMOVE */
int collision_test(t_point pos);
void multiple_ray_test(t_data *data, t_ray *rays);


/* PLAYER */
void	player_init(t_player *player);
void	player_mouvement_handler(t_game *gamestate);
void	player_recalulate_dir(t_player *player);
void	update_player(t_game *gamestate);

/* INPUT*/
int		key_press(int keycode, t_key *keys);
int		key_release(int keycode, t_key *keys);


/* RENDERING */
void	draw_line(t_data *data, t_point start, t_point end, int color);
void	draw_circle(t_data *data, t_point center, int radius, int color);
void	render_player(t_data *data);
int		rendering_all(t_data *data);

/* MATH */
double	absv(double i);
t_point	new_point(double x, double y);
t_point	ingame_to_map_position(t_point point);
t_point	to_engine_scale(t_point p);
t_point	to_map_scale(t_point p);
t_point	pts_floor(t_point p);



/* RAYCASTING */
t_point	hit_wall_pos(t_point p1, t_point p2);
t_ray	build_ray(t_dda dda, t_point player_pos, int side);
t_ray	dda(t_point pos, t_point ray_dir, char **map);

int		raycasting(t_game *gamestate, t_data *data);

/* WORLD */
char	map_zone_check(t_point point, t_map *map);
int		pos_is_wall(t_point point, t_map *map);

/* MINILIBX */
int		close_window(t_data *d);

/* GAME */
void	game_launch(t_data data);
void	update_gamestate(t_data *data);
int		game_loop(t_data *data);
void	game_launch(t_data data);


//Romeo
/* PARSING */

int		print_error(char *msg);

int		check_inputs(int argc, char **argv);

void	init_game(t_data *data, t_game *game);

int		is_empty_line(char *line);
char	**read_file(char *path);
int		dispatch_element(char *line, t_map *map);
int		parse_map(char *path, t_game *game);

int		check_chars(t_game *game);
int		validate_map(t_game *game);

int		init_mlx(t_data *data);

int		start_game(t_data *data);

void	free_tab(char **tab);
void	free_map(t_map *map);
void	free_all(t_data *data);
void	error_exit(t_data *data, char *msg);

#endif
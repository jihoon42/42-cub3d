/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/14 17:15:17 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <math.h>
# include "libft.h"
# include "mlx.h"
# include "keys.h"

/*
** ---------------------------------------------------------------------------
** Window
** ---------------------------------------------------------------------------
*/
# define WIN_W 1024
# define WIN_H 768
# define WIN_TITLE "cub3D"
# define READ_CHUNK 4096

/*
** Sanity limits. A .cub file that respects the rules never comes close;
** they only stop a pathological file from exhausting memory (the map is
** padded to a rectangle) or from feeding MiniLibX's XPM loader dimensions
** it cannot handle.
*/
# define MAP_MAX_CELLS 16777216
# define TEX_MAX_SIZE 4096
# define XPM_MAX_COLORS 65536
# define XPM_MAX_CPP 8
# define DDA_INF 1e30
# define FOV 1.0471975512
# define PLAYER_RADIUS 0.2
# define MOVE_SPEED 0.08
/*
** ---------------------------------------------------------------------------
** Map characters
** ---------------------------------------------------------------------------
** MAP_CHARS   : every character allowed inside the map block.
** SPAWN_CHARS : the player start characters (exactly one must appear).
** The predicates in srcs/parse/map_chars.c are the ONLY code that knows
** what a character means. Bonus symbols (doors, sprites, ...) are added
** there, and nowhere else.
*/
# define MAP_CHARS "01NSEW "
# define SPAWN_CHARS "NSEW"

/*
** ---------------------------------------------------------------------------
** Identifiers
** ---------------------------------------------------------------------------
** t_tex_id indexes the texture arrays. Order matters: it matches the
** element identifiers NO, SO, WE, EA (see element_id()).
** t_elem_id extends it with the two colors; it indexes t_scene.seen.
*/
typedef enum e_tex_id
{
	TEX_NO,
	TEX_SO,
	TEX_WE,
	TEX_EA,
	TEX_COUNT
}	t_tex_id;

typedef enum e_elem_id
{
	EL_NO,
	EL_SO,
	EL_WE,
	EL_EA,
	EL_F,
	EL_C,
	EL_COUNT
}	t_elem_id;

typedef enum e_line_kind
{
	LINE_BLANK,
	LINE_ELEMENT,
	LINE_MAP,
	LINE_UNKNOWN
}	t_line_kind;

/*
** ---------------------------------------------------------------------------
** Data contract between the parser and the engine
** ---------------------------------------------------------------------------
** t_img   : one MiniLibX image. addr/bpp/line_len/endian come from
**           mlx_get_data_addr(); w/h are the pixel size.
**
** t_map   : grid has h rows, each exactly w characters long (shorter rows
**           are padded with ' ' on the right) and NUL-terminated; grid[h]
**           is NULL. Row 0 is the first map line of the file, so y grows
**           downwards, x grows to the right. spawn_x/spawn_y is the cell of
**           the player start, spawn_dir is its character ('N','S','E','W').
**           The engine converts spawn_dir into its own dir/plane vectors:
**           that convention belongs to the raycaster, not to the parser.
**
** t_scene : tex[] are loaded textures (never NULL after load_textures()),
**           floor_color/ceil_color are packed 0x00RRGGBB colors.
**           tex_path[] and seen[] are parser bookkeeping.
**
** Invariants guaranteed once parse_scene_file() and load_textures() return:
**   - every character of grid is in MAP_CHARS;
**   - exactly one spawn character exists, and it is at (spawn_x, spawn_y);
**   - every walkable cell ('0' or spawn) has its four neighbours (up, down,
**     left, right) inside the grid and none of them is a ' ' cell, so a ray
**     or a player moving one axis at a time can never leave the map;
**   - all four textures loaded, both colors set exactly once.
*/
typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		w;
	int		h;
}	t_img;

typedef struct s_hit
{
	double	x;
	double	y;
	double	distance;
	double	ray_x;
	double	ray_y;
	int		map_x;
	int		map_y;
	int		side;
	int		line_height;
}	t_hit;

typedef struct s_texcol
{
	int		start;
	int		end;
	int		tex_x;
	int		tex_y;
	double	step;
	double	pos;
}	t_texcol;

typedef struct s_dda
{
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
}	t_dda;

typedef struct s_player
{
	double	x;
	double	y;
	double	angle;
}	t_player;

typedef struct s_map
{
	char	**grid;
	int		w;
	int		h;
	int		spawn_x;
	int		spawn_y;
	char	spawn_dir;
}	t_map;

typedef struct s_scene
{
	char	*tex_path[TEX_COUNT];
	t_img	tex[TEX_COUNT];
	int		floor_color;
	int		ceil_color;
	int		seen[EL_COUNT];
}	t_scene;

/*
** t_game is the single object passed to every hook. mlx/win/frame are the
** MiniLibX handles (frame is the WIN_W x WIN_H image drawn each frame).
** lines/tokens are temporary parser storage: keeping them here lets
** cleanup() free them on any error path without extra bookkeeping.
** Engine state (player position, direction, camera plane, key states...)
** is meant to be added here by the raycasting side.
*/
typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_map		map;
	t_player	player;
	t_scene		scene;
	char		**lines;
	char		**tokens;
}	t_game;

/*
** error.c
*/
void	cleanup(t_game *game);
void	clean_exit(t_game *game, int code);
void	error_exit(t_game *game, const char *msg);
void	error_exit_line(t_game *game, const char *msg, const char *line);

/*
** parse/
*/
void	parse_scene_file(t_game *game, const char *path);
void	read_scene_lines(t_game *game, const char *path);
char	*read_file_content(int fd);
char	**split_lines(const char *s);
void	check_texture_file(t_game *game, const char *path);
void	parse_element(t_game *game, const char *line);
void	check_elements_complete(t_game *game, const char *map_line);
void	set_color(t_game *game, int id, const char *value);
void	parse_map(t_game *game, size_t start);
void	validate_map(t_game *game);
void	init_player(t_game *game);
int		is_map_char(char c);
int		is_spawn_char(char c);
int		is_walkable(char c);
int		is_void(char c);
void	free_tab(char **tab);
int		is_blank_line(const char *line);
int		element_id(const char *s);
int		line_kind(const char *line);

/*
** mlx/
*/
void	init_mlx(t_game *game);
void	open_window(t_game *game);
void	load_textures(t_game *game);
void	setup_hooks(t_game *game);
int		on_key_press(int key, t_game *game);
int		on_close(t_game *game);
void	put_pixel(t_img *img, int x, int y, int color);
int		render_frame(t_game *game);
void	platform_release_mlx(void *mlx);
void	draw_column(t_game *game, int x, t_hit *hit);
t_hit	dda(t_game *game, double ray_x, double ray_y);
void	render_raycast(t_game *game);
void	move_player(t_game *game, double speed);
/*
** texture/
*/
t_img	*select_texture(t_game *game, t_hit *hit);
int		get_texture_x(t_img *tex, t_hit *hit);
int		get_texture_pixel(t_img *tex, int x, int y);
void	draw_textured_wall(t_game *game, int x, t_hit *hit);

#endif

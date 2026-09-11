/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	check_chars(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.h)
	{
		x = 0;
		while (x < game->map.w)
		{
			if (!is_map_char(game->map.grid[y][x]))
				error_exit_line(game, "invalid character in map (allowed: "
					"0 1 N S E W space)", game->map.grid[y]);
			x++;
		}
		y++;
	}
}

static void	find_spawn(t_game *game)
{
	int	y;
	int	x;
	int	count;

	count = 0;
	y = 0;
	while (y < game->map.h)
	{
		x = 0;
		while (x < game->map.w)
		{
			if (is_spawn_char(game->map.grid[y][x]))
			{
				game->map.spawn_x = x;
				game->map.spawn_y = y;
				game->map.spawn_dir = game->map.grid[y][x];
				count++;
			}
			x++;
		}
		y++;
	}
	if (count != 1)
		error_exit(game, "map must contain exactly one player (N, S, E or W)");
}

/*
** A cell counts as void when it is outside the grid or is a ' ' cell.
*/
static int	is_void_at(t_game *game, int x, int y)
{
	if (x < 0 || y < 0 || x >= game->map.w || y >= game->map.h)
		return (1);
	return (is_void(game->map.grid[y][x]));
}

/*
** Closure rule: every walkable cell must have its four orthogonal
** neighbours inside the grid and none of them void. Diagonal neighbours
** are not checked: a DDA ray and a player moving along one axis at a time
** can only reach a cell through one of its four sides, so a wall on each
** side is enough to keep them in. (Walls themselves may touch void.)
*/
static void	check_closed(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.h)
	{
		x = 0;
		while (x < game->map.w)
		{
			if (is_walkable(game->map.grid[y][x])
				&& (is_void_at(game, x - 1, y) || is_void_at(game, x + 1, y)
					|| is_void_at(game, x, y - 1)
					|| is_void_at(game, x, y + 1)))
				error_exit(game, "map is not closed by walls");
			x++;
		}
		y++;
	}
}

void	validate_map(t_game *game)
{
	check_chars(game);
	find_spawn(game);
	check_closed(game);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 17:39:17 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:39:28 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_wall(t_game *game, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)x;
	map_y = (int)y;
	if (map_x < 0 || map_x >= game->map.w)
		return (1);
	if (map_y < 0 || map_y >= game->map.h)
		return (1);
	if (!is_walkable(game->map.grid[map_y][map_x]))
		return (1);
	return (0);
}

static int	can_move(t_game *game, double x, double y)
{
	if (is_wall(game, x - PLAYER_RADIUS, y - PLAYER_RADIUS))
		return (0);
	if (is_wall(game, x + PLAYER_RADIUS, y - PLAYER_RADIUS))
		return (0);
	if (is_wall(game, x - PLAYER_RADIUS, y + PLAYER_RADIUS))
		return (0);
	if (is_wall(game, x + PLAYER_RADIUS, y + PLAYER_RADIUS))
		return (0);
	return (1);
}

void	move_player(t_game *game, double speed)
{
	double	new_x;
	double	new_y;

	new_x = game->player.x
		+ cos(game->player.angle) * speed;
	new_y = game->player.y
		+ sin(game->player.angle) * speed;
	if (can_move(game, new_x, game->player.y))
		game->player.x = new_x;
	if (can_move(game, game->player.x, new_y))
		game->player.y = new_y;
}

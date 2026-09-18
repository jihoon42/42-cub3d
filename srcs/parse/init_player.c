/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 17:16:07 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:40:21 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_player(t_game *game)
{
	game->player.x = game->map.spawn_x + 0.5;
	game->player.y = game->map.spawn_y + 0.5;
	if (game->map.spawn_dir == 'N')
		game->player.angle = 3.0 * M_PI / 2.0;
	else if (game->map.spawn_dir == 'E')
		game->player.angle = 0.0;
	else if (game->map.spawn_dir == 'S')
		game->player.angle = M_PI / 2.0;
	else if (game->map.spawn_dir == 'W')
		game->player.angle = M_PI;
}

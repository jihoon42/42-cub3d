/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_column.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 17:38:28 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:38:32 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_ceiling(t_game *game, int x, int end)
{
	int	y;

	y = 0;
	while (y < end)
	{
		put_pixel(&game->frame, x, y, game->scene.ceil_color);
		y++;
	}
}

static void	draw_wall(t_game *game, int x, int start, int end)
{
	int	y;
	int	color;

	color = 0x00FFFFFF;
	y = start;
	while (y < end)
	{
		put_pixel(&game->frame, x, y, color);
		y++;
	}
}

static void	draw_floor(t_game *game, int x, int start)
{
	int	y;

	y = start;
	while (y < WIN_H)
	{
		put_pixel(&game->frame, x, y, game->scene.floor_color);
		y++;
	}
}

void	draw_column(t_game *game, int x, t_hit *hit)
{
	int	start;
	int	end;

	start = (WIN_H - hit->line_height) / 2;
	end = start + hit->line_height;
	if (start < 0)
		start = 0;
	if (end > WIN_H)
		end = WIN_H;
	draw_ceiling(game, x, start);
	draw_wall(game, x, start, end);
	draw_floor(game, x, end);
}

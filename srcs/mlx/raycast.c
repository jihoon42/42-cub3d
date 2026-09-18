/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 17:03:42 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:38:50 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	get_ray_angle(t_game *game, int x)
{
	double	camera_x;

	camera_x = (double)x / (double)WIN_W;
	return (game->player.angle - FOV / 2.0 + camera_x * FOV);
}

static void	cast_column(t_game *game, int x)
{
	double	ray_angle;
	double	ray_x;
	double	ray_y;
	t_hit	hit;

	ray_angle = get_ray_angle(game, x);
	ray_x = cos(ray_angle);
	ray_y = sin(ray_angle);
	hit = dda(game, ray_x, ray_y);
	hit.ray_x = ray_x;
	hit.ray_y = ray_y;
	hit.distance *= cos(ray_angle - game->player.angle);
	hit.line_height = (int)(WIN_H / hit.distance);
	draw_textured_wall(game, x, &hit);
}

void	render_raycast(t_game *game)
{
	int	x;

	x = 0;
	while (x < WIN_W)
	{
		cast_column(game, x);
		x++;
	}
}

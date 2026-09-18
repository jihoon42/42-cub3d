/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 17:16:52 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:38:06 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//delta_x,delta_y init;
static void	init_delta(t_dda *dda, double ray_x, double ray_y)
{
	if (ray_x == 0.0)
		dda->delta_x = DDA_INF;
	else
		dda->delta_x = fabs(1.0 / ray_x);
	if (ray_y == 0.0)
		dda->delta_y = DDA_INF;
	else
		dda->delta_y = fabs(1.0 / ray_y);
}

// move ray dir step and init side_lens x,y
static void	init_step(t_dda *dda, t_game *game,
	double ray_x, double ray_y)
{
	dda->map_x = (int)game->player.x;
	dda->map_y = (int)game->player.y;
	if (ray_x < 0.0)
	{
		dda->step_x = -1;
		dda->side_x = (game->player.x - dda->map_x) * dda->delta_x;
	}
	else
	{
		dda->step_x = 1;
		dda->side_x = (dda->map_x + 1.0 - game->player.x)
			* dda->delta_x;
	}
	if (ray_y < 0.0)
	{
		dda->step_y = -1;
		dda->side_y = (game->player.y - dda->map_y) * dda->delta_y;
	}
	else
	{
		dda->step_y = 1;
		dda->side_y = (dda->map_y + 1.0 - game->player.y)
			* dda->delta_y;
	}
}

//start ray
static void	walk_dda(t_dda *dda, t_game *game)
{
	while (1)
	{
		if (dda->side_x < dda->side_y)
		{
			dda->side_x += dda->delta_x;
			dda->map_x += dda->step_x;
			dda->side = 0;
		}
		else
		{
			dda->side_y += dda->delta_y;
			dda->map_y += dda->step_y;
			dda->side = 1;
		}
		if (dda->map_x < 0 || dda->map_x >= game->map.w)
			return ;
		if (dda->map_y < 0 || dda->map_y >= game->map.h)
			return ;
		if (!is_walkable(game->map.grid[dda->map_y][dda->map_x]))
			return ;
	}
}

//insert hit data;
static t_hit	make_hit(t_game *game, t_dda *dda,
	double ray_x, double ray_y)
{
	t_hit	hit;
	double	distance;

	if (dda->side == 0)
		distance = dda->side_x - dda->delta_x;
	else
		distance = dda->side_y - dda->delta_y;
	if (distance < 0.000001)
		distance = 0.000001;
	hit.x = game->player.x + ray_x * distance;
	hit.y = game->player.y + ray_y * distance;
	hit.distance = distance;
	hit.map_x = dda->map_x;
	hit.map_y = dda->map_y;
	hit.side = dda->side;
	hit.line_height = (int)(WIN_H / distance);
	hit.ray_x = ray_x;
	hit.ray_y = ray_y;
	return (hit);
}

t_hit	dda(t_game *game, double ray_x, double ray_y)
{
	t_dda	dda_data;

	init_delta(&dda_data, ray_x, ray_y);
	init_step(&dda_data, game, ray_x, ray_y);
	walk_dda(&dda_data, game);
	return (make_hit(game, &dda_data, ray_x, ray_y));
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 17:11:31 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:37:47 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_img	*select_texture(t_game *game, t_hit *hit)
{
	if (hit->side == 0)
	{
		if (hit->ray_x > 0)
			return (&game->scene.tex[TEX_WE]);
		return (&game->scene.tex[TEX_EA]);
	}
	if (hit->ray_y > 0)
		return (&game->scene.tex[TEX_NO]);
	return (&game->scene.tex[TEX_SO]);
}

static double	get_wall_pos(t_hit *hit)
{
	double	wall_pos;

	if (hit->side == 0)
	{
		wall_pos = hit->y;
	}
	else
	{
		wall_pos = hit->x;
	}
	wall_pos -= floor(wall_pos);
	return (wall_pos);
}

int	get_texture_x(t_img *tex, t_hit *hit)
{
	double	wall_pos;
	int		tex_x;

	wall_pos = get_wall_pos(hit);
	tex_x = (int)(wall_pos * tex->w);
	if (hit->side == 0 && hit->ray_x > 0)
		tex_x = tex->w - tex_x - 1;
	if (hit->side == 1 && hit->ray_y < 0)
		tex_x = tex->w - tex_x - 1;
	return (tex_x);
}

int	get_texture_pixel(t_img *tex, int x, int y)
{
	char	*pixel;

	pixel = tex->addr;
	pixel += y * tex->line_len;
	pixel += x * (tex->bpp / 8);
	return (*(unsigned int *)pixel);
}

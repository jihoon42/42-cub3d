/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 17:03:35 by sjoung            #+#    #+#             */
/*   Updated: 2026/09/14 17:39:32 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_draw_range(t_texcol *col, t_hit *hit)
{
	int	raw_start;

	raw_start = (WIN_H - hit->line_height) / 2;
	col->start = raw_start;
	col->end = raw_start + hit->line_height;
	if (col->start < 0)
		col->start = 0;
	if (col->end > WIN_H)
		col->end = WIN_H;
}

static void	init_texcol(t_texcol *col, t_img *tex, t_hit *hit)
{
	int	raw_start;

	raw_start = (WIN_H - hit->line_height) / 2;
	set_draw_range(col, hit);
	col->tex_x = get_texture_x(tex, hit);
	col->step = (double)tex->h / hit->line_height;
	col->pos = (col->start - raw_start) * col->step;
}

static void	put_texture_column(t_game *game, t_img *tex,
	t_texcol *col, int x)
{
	int	y;
	int	color;

	y = col->start;
	while (y < col->end)
	{
		col->tex_y = (int)col->pos;
		if (col->tex_y >= tex->h)
			col->tex_y = tex->h - 1;
		color = get_texture_pixel(tex, col->tex_x, col->tex_y);
		put_pixel(&game->frame, x, y, color);
		col->pos += col->step;
		y++;
	}
}

void	draw_textured_wall(t_game *game, int x, t_hit *hit)
{
	t_texcol	col;
	t_img		*tex;

	tex = select_texture(game, hit);
	init_texcol(&col, tex, hit);
	put_texture_column(game, tex, &col, x);
}

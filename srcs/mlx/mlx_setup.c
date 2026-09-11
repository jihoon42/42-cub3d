/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_setup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:22:15 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		error_exit(game, "mlx_init failed");
}

/*
** Creates the window and the frame image that render_frame() draws into.
** One full-window image, written pixel by pixel and pushed once per frame
** with mlx_put_image_to_window, is the recommended MiniLibX pattern.
*/
void	open_window(t_game *game)
{
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, WIN_TITLE);
	if (!game->win)
		error_exit(game, "cannot create window");
	game->frame.w = WIN_W;
	game->frame.h = WIN_H;
	game->frame.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->frame.ptr)
		error_exit(game, "cannot create frame image");
	game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,
			&game->frame.line_len, &game->frame.endian);
	if (!game->frame.addr)
		error_exit(game, "cannot access frame image data");
}

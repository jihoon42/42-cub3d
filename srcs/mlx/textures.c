/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:22:26 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	load_one(t_game *game, t_img *img, char *path)
{
	img->ptr = mlx_xpm_file_to_image(game->mlx, path, &img->w, &img->h);
	if (!img->ptr)
		error_exit_line(game, "cannot load texture (not a valid XPM file?)",
			path);
	if (img->w <= 0 || img->h <= 0)
		error_exit_line(game, "texture has invalid dimensions", path);
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line_len,
			&img->endian);
	if (!img->addr)
		error_exit(game, "cannot access texture data");
}

/*
** Turns the four validated paths into MiniLibX images. Needs mlx_init()
** first, which is why this runs after the parser instead of inside it.
** After this, tex[i].addr can be sampled directly: the pixel (x, y) of
** texture i is the unsigned int at addr + y * line_len + x * (bpp / 8).
*/
void	load_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		load_one(game, &game->scene.tex[i], game->scene.tex_path[i]);
		i++;
	}
}

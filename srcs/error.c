/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:22:05 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	destroy_images(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->scene.tex[i].ptr)
			mlx_destroy_image(game->mlx, game->scene.tex[i].ptr);
		game->scene.tex[i].ptr = NULL;
		i++;
	}
	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	game->frame.ptr = NULL;
}

/*
** Releases everything t_game may own, in any state: safe to call after a
** failure at any step of main(), and safe to call twice. Anything the
** engine allocates later must be released here as well.
*/
void	cleanup(t_game *game)
{
	int	i;

	free_tab(game->lines);
	game->lines = NULL;
	free_tab(game->tokens);
	game->tokens = NULL;
	free_tab(game->map.grid);
	game->map.grid = NULL;
	i = 0;
	while (i < TEX_COUNT)
	{
		free(game->scene.tex_path[i]);
		game->scene.tex_path[i] = NULL;
		i++;
	}
	if (game->mlx)
		destroy_images(game);
	if (game->mlx && game->win)
		mlx_destroy_window(game->mlx, game->win);
	game->win = NULL;
	if (game->mlx)
		platform_release_mlx(game->mlx);
	game->mlx = NULL;
}

void	clean_exit(t_game *game, int code)
{
	cleanup(game);
	exit(code);
}

void	error_exit(t_game *game, const char *msg)
{
	ft_putstr_fd("Error\n", 2);
	if (msg)
	{
		ft_putstr_fd((char *)msg, 2);
		ft_putstr_fd("\n", 2);
	}
	clean_exit(game, 1);
}

/*
** Same as error_exit, with the offending line (or value) appended so the
** message points at what is wrong in the file.
*/
void	error_exit_line(t_game *game, const char *msg, const char *line)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd((char *)msg, 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd((char *)line, 2);
	ft_putstr_fd("\n", 2);
	clean_exit(game, 1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 18:13:26 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Program flow. Every step either succeeds or calls error_exit(), which
** prints "Error\n<message>", frees everything allocated so far and exits.
**   1. parse_scene_file : read + validate the .cub file into game.map/scene
**   2. init_mlx         : mlx_init (needed before textures can be loaded)
**   3. load_textures    : XPM files -> game.scene.tex[] (fails on bad XPM)
**   4. open_window      : window + frame image
**   5. setup_hooks      : ESC, window close, render_frame every loop turn
*/
int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2)
		error_exit(&game, "usage: ./cub3D <scene.cub>");
	parse_scene_file(&game, argv[1]);
	init_player(&game);
	init_mlx(&game);
	load_textures(&game);
	open_window(&game);
	setup_hooks(&game);
	mlx_loop(game.mlx);
	clean_exit(&game, 0);
	return (0);
}

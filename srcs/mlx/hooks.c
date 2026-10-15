/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 18:52:32 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	on_key_press(int key, t_game *game)
{
	if (key == KEY_ESC)
		clean_exit(game, 0);
	if (key == KEY_W)
		move_player(game, game->player.angle);
	else if (key == KEY_S)
		move_player(game, game->player.angle + M_PI);
	else if (key == KEY_A)
		move_player(game, game->player.angle - M_PI / 2.0);
	else if (key == KEY_D)
		move_player(game, game->player.angle + M_PI / 2.0);
	else if (key == KEY_LEFT)
		game->player.angle -= 0.05;
	else if (key == KEY_RIGHT)
		game->player.angle += 0.05;
	return (0);
}

int	on_close(t_game *game)
{
	clean_exit(game, 0);
	return (0);
}

/*
** ESC and the window's red cross both exit cleanly. render_frame() is
** registered as the loop hook, so it runs continuously; the engine can
** either keep that (redraw every frame, needed for animations or mouse
** look) or replace it with redraw-on-input. Movement keys are not handled
** here on purpose: how keys are tracked (press/release state array or
** direct handling) is an engine decision.
*/
void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, EV_KEY_PRESS, MASK_KEY_PRESS, on_key_press, game);
	mlx_hook(game->win, EV_DESTROY, MASK_DESTROY, on_close, game);
	mlx_loop_hook(game->mlx, render_frame, game);
}

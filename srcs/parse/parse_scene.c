/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/14 17:41:09 by sjoung           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Consumes the element section: blank lines are skipped, element lines are
** parsed, and the first map line ends the section. Returns the index of
** that first map line (or of the terminating NULL when there is no map).
*/
static size_t	parse_header(t_game *game)
{
	size_t	i;
	int		kind;

	i = 0;
	while (game->lines[i])
	{
		kind = line_kind(game->lines[i]);
		if (kind == LINE_MAP)
			break ;
		if (kind == LINE_UNKNOWN)
			error_exit_line(game, "unknown element identifier", game->lines[i]);
		if (kind == LINE_ELEMENT)
			parse_element(game, game->lines[i]);
		i++;
	}
	return (i);
}

/*
** Entry point of the parser: after it returns, game->map and game->scene
** satisfy the invariants documented in cub3d.h, except that textures are
** still paths (load_textures() turns them into images once mlx exists).
*/
void	parse_scene_file(t_game *game, const char *path)
{
	size_t	map_start;

	read_scene_lines(game, path);
	map_start = parse_header(game);
	check_elements_complete(game, game->lines[map_start]);
	parse_map(game, map_start);
	validate_map(game);
	free_tab(game->lines);
	game->lines = NULL;
}

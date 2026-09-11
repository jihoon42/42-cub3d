/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_element.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** The file is checked to be a readable, sane-looking XPM (parse_xpm.c);
** the actual decoding is done by MiniLibX in load_textures().
*/
static void	set_texture_path(t_game *game, int id, const char *value)
{
	check_texture_file(game, value);
	game->scene.tex_path[id] = ft_strdup(value);
	if (!game->scene.tex_path[id])
		error_exit(game, "memory allocation failed");
}

/*
** An element line is "<ID> <value>", possibly surrounded by extra spaces.
** Exactly one value: "NO" alone and "NO a b" are both errors, and so is a
** color written with spaces ("F 220, 100, 0"). Each identifier may appear
** once. Tokens live in game->tokens so that an error in the middle of the
** parse still frees them through cleanup().
*/
void	parse_element(t_game *game, const char *line)
{
	int	id;

	game->tokens = ft_split(line, ' ');
	if (!game->tokens || !game->tokens[0])
		error_exit(game, "memory allocation failed");
	id = element_id(game->tokens[0]);
	if (id < 0)
		error_exit_line(game, "unknown element identifier", line);
	if (!game->tokens[1] || game->tokens[2])
		error_exit_line(game, "element must be \"<ID> <value>\"", line);
	if (game->scene.seen[id])
		error_exit_line(game, "duplicate element", line);
	game->scene.seen[id] = 1;
	if (id <= EL_EA)
		set_texture_path(game, id, game->tokens[1]);
	else
		set_color(game, id, game->tokens[1]);
	free_tab(game->tokens);
	game->tokens = NULL;
}

/*
** map_line is the line where the map starts (NULL when there is none).
** When an element is missing and a map line exists, that line is shown:
** a malformed element ("NO./a.xpm", "NO<tab>./a.xpm") starts with a map
** character and is the most likely culprit.
*/
void	check_elements_complete(t_game *game, const char *map_line)
{
	int	i;

	i = 0;
	while (i < EL_COUNT)
	{
		if (!game->scene.seen[i] && map_line)
			error_exit_line(game, "missing element (NO, SO, WE, EA, F, C are "
				"required before the map), or malformed line", map_line);
		if (!game->scene.seen[i])
			error_exit(game, "missing element (NO, SO, WE, EA, F, C are "
				"required before the map)");
		i++;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** The map is the block of consecutive non-blank lines starting at `start`.
** The first blank line ends it; anything non-blank after that is an
** error, because the map must be the last element and cannot contain
** empty lines. Returns the number of map lines.
*/
static size_t	count_map_lines(t_game *game, size_t start)
{
	size_t	i;
	size_t	count;

	i = start;
	count = 0;
	while (game->lines[i] && !is_blank_line(game->lines[i]))
	{
		if (line_kind(game->lines[i]) == LINE_ELEMENT)
			error_exit_line(game, "the map must be the last element",
				game->lines[i]);
		count++;
		i++;
	}
	while (game->lines[i])
	{
		if (!is_blank_line(game->lines[i]))
			error_exit_line(game, "empty line inside the map, or content after "
				"it", game->lines[i]);
		i++;
	}
	if (count == 0)
		error_exit(game, "missing map");
	return (count);
}

static size_t	max_width(char **lines, size_t start, size_t count)
{
	size_t	w;
	size_t	len;

	w = 0;
	while (count > 0)
	{
		len = ft_strlen(lines[start]);
		if (len > w)
			w = len;
		start++;
		count--;
	}
	return (w);
}

/*
** Copies a line into a fresh buffer of exactly `w` characters, padding the
** right side with spaces (void), so that every row has the same length.
*/
static char	*pad_line(const char *line, size_t w)
{
	char	*row;
	size_t	len;

	row = ft_calloc(w + 1, sizeof(char));
	if (!row)
		return (NULL);
	ft_memset(row, ' ', w);
	len = ft_strlen(line);
	ft_memcpy(row, line, len);
	return (row);
}

/*
** Builds game->map.grid (h rows of w chars, NULL-terminated array) from
** game->lines[start..]. Characters are not checked here: validate_map()
** does that on the finished grid.
*/
void	parse_map(t_game *game, size_t start)
{
	size_t	count;
	size_t	i;

	count = count_map_lines(game, start);
	game->map.h = (int)count;
	game->map.w = (int)max_width(game->lines, start, count);
	if ((size_t)game->map.w * count > MAP_MAX_CELLS)
		error_exit(game, "map is too large");
	game->map.grid = ft_calloc(count + 1, sizeof(char *));
	if (!game->map.grid)
		error_exit(game, "memory allocation failed");
	i = 0;
	while (i < count)
	{
		game->map.grid[i] = pad_line(game->lines[start + i], game->map.w);
		if (!game->map.grid[i])
			error_exit(game, "memory allocation failed");
		i++;
	}
}

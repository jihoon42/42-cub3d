/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_tab(char **tab)
{
	size_t	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

/*
** A line is blank when it contains only spaces and tabs (or nothing).
*/
int	is_blank_line(const char *line)
{
	while (*line == ' ' || *line == '\t')
		line++;
	return (*line == '\0');
}

/*
** True when s starts with key and the key is terminated by a space or the
** end of the string, so that "NO ./a.xpm" matches "NO" but "NORTH" and
** "N0111" do not.
*/
static int	match_key(const char *s, const char *key)
{
	size_t	len;

	len = ft_strlen(key);
	if (ft_strncmp(s, key, len) != 0)
		return (0);
	return (s[len] == ' ' || s[len] == '\0');
}

/*
** Single place that knows the element identifiers. Returns a t_elem_id or
** -1. New identifiers (bonus: door texture, ...) are added here, with a
** matching entry in t_elem_id and a handler in parse_element().
*/
int	element_id(const char *s)
{
	if (match_key(s, "NO"))
		return (EL_NO);
	if (match_key(s, "SO"))
		return (EL_SO);
	if (match_key(s, "WE"))
		return (EL_WE);
	if (match_key(s, "EA"))
		return (EL_EA);
	if (match_key(s, "F"))
		return (EL_F);
	if (match_key(s, "C"))
		return (EL_C);
	return (-1);
}

/*
** Classifies a line of the scene file. Leading spaces are skipped so that
** an indented map line is still a map line. A tab is never part of an
** identifier or of the map, so a line starting with one is LINE_UNKNOWN.
*/
int	line_kind(const char *line)
{
	if (is_blank_line(line))
		return (LINE_BLANK);
	while (*line == ' ')
		line++;
	if (element_id(line) >= 0)
		return (LINE_ELEMENT);
	if (is_map_char(*line))
		return (LINE_MAP);
	return (LINE_UNKNOWN);
}

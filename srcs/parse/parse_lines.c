/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_lines.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static size_t	count_lines(const char *s)
{
	size_t	count;

	count = 1;
	while (*s)
	{
		if (*s == '\n')
			count++;
		s++;
	}
	return (count);
}

static size_t	line_end(const char *s, size_t start)
{
	while (s[start] && s[start] != '\n')
		start++;
	return (start);
}

/*
** Copies s[start..end) into a fresh string. ft_substr is avoided on
** purpose: it measures the whole remaining buffer for every line, which
** made huge files quadratic.
*/
static char	*copy_line(const char *s, size_t start, size_t end)
{
	char	*line;

	line = ft_calloc(end - start + 1, sizeof(char));
	if (!line)
		return (NULL);
	ft_memcpy(line, s + start, end - start);
	return (line);
}

/*
** Splits on '\n' into a NULL-terminated array. Unlike ft_split, empty
** lines are kept: the parser needs them to detect blank lines inside the
** map. A trailing '\n' yields one final empty line, which is harmless.
*/
char	**split_lines(const char *s)
{
	char	**lines;
	size_t	i;
	size_t	start;
	size_t	end;

	lines = ft_calloc(count_lines(s) + 1, sizeof(char *));
	if (!lines)
		return (NULL);
	i = 0;
	start = 0;
	while (1)
	{
		end = line_end(s, start);
		lines[i] = copy_line(s, start, end);
		if (!lines[i])
		{
			free_tab(lines);
			return (NULL);
		}
		i++;
		if (!s[end])
			break ;
		start = end + 1;
	}
	return (lines);
}

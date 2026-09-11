/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_xpm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 23:35:24 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 15:05:04 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Reads one positive decimal number at s[*i] (leading blanks skipped).
** Returns -1 when there is none or when it exceeds max.
*/
static long	read_number(const char *s, size_t *i, long max)
{
	long	value;
	size_t	digits;

	while (s[*i] == ' ' || s[*i] == '\t')
		(*i)++;
	value = 0;
	digits = 0;
	while (ft_isdigit(s[*i]) && value <= max)
	{
		value = value * 10 + (s[*i] - '0');
		digits++;
		(*i)++;
	}
	if (digits == 0 || value < 1 || value > max)
		return (-1);
	return (value);
}

/*
** The XPM "values" string is the first string literal of the file:
** "<width> <height> <ncolors> <chars per pixel>".
*/
static int	values_are_sane(const char *content)
{
	const char	*v;
	size_t		i;

	v = ft_strchr(content, '"');
	if (!v)
		return (0);
	v++;
	i = 0;
	if (read_number(v, &i, TEX_MAX_SIZE) < 0)
		return (0);
	if (read_number(v, &i, TEX_MAX_SIZE) < 0)
		return (0);
	if (read_number(v, &i, XPM_MAX_COLORS) < 0)
		return (0);
	if (read_number(v, &i, XPM_MAX_CPP) < 0)
		return (0);
	return (1);
}

static int	is_ascii(const char *s)
{
	while (*s)
	{
		if ((unsigned char)*s > 127)
			return (0);
		s++;
	}
	return (1);
}

/*
** Pre-flight check of a texture before MiniLibX touches it. The MiniLibX
** XPM loader trusts the header blindly (negative or huge sizes and
** non-ASCII colour keys make it crash), so the file must be readable
** text, 7-bit ASCII, and declare sane "width height ncolors cpp" values.
** Whether the pixel data is complete stays MiniLibX's call, in
** load_textures().
*/
void	check_texture_file(t_game *game, const char *path)
{
	int		fd;
	char	*content;
	int		ok;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		error_exit_line(game, "cannot open texture file", path);
	content = read_file_content(fd);
	close(fd);
	if (!content)
		error_exit_line(game, "cannot read texture file (XPM text expected)",
			path);
	ok = 0;
	if (is_ascii(content))
		ok = values_are_sane(content);
	free(content);
	if (!ok)
		error_exit_line(game, "texture is not a usable XPM file", path);
}

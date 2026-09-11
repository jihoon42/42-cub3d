/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** The name must end with ".cub" and have something before it: "x.cub" and
** "dir/x.cub" pass, ".cub" and "dir/.cub" do not.
*/
static int	has_cub_extension(const char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len < 5)
		return (0);
	if (ft_strncmp(path + len - 4, ".cub", 4) != 0)
		return (0);
	if (path[len - 5] == '/')
		return (0);
	return (1);
}

/*
** Doubles the buffer (geometric growth keeps reading linear in the file
** size). content is consumed; NULL on allocation failure.
*/
static char	*grow_buffer(char *content, size_t len, size_t *cap)
{
	char	*bigger;

	*cap = *cap * 2 + READ_CHUNK;
	bigger = ft_calloc(*cap + 1, sizeof(char));
	if (!bigger)
	{
		free(content);
		return (NULL);
	}
	if (content)
		ft_memcpy(bigger, content, len);
	free(content);
	return (bigger);
}

/*
** Reads one chunk at dst. Returns the byte count, 0 at end of file, -1 on
** a read error or when the chunk contains a NUL byte (binary content).
*/
static ssize_t	read_chunk(int fd, char *dst)
{
	ssize_t	n;

	n = read(fd, dst, READ_CHUNK);
	if (n > 0 && ft_memchr(dst, '\0', n))
		return (-1);
	return (n);
}

/*
** Reads the whole file into one NUL-terminated buffer. Returns NULL on a
** read error (a directory, for instance), on binary content or on
** allocation failure. Also used for the XPM pre-check.
*/
char	*read_file_content(int fd)
{
	char	*content;
	size_t	len;
	size_t	cap;
	ssize_t	n;

	cap = 0;
	len = 0;
	content = grow_buffer(NULL, 0, &cap);
	n = 1;
	while (content && n > 0)
	{
		if (cap - len < READ_CHUNK)
			content = grow_buffer(content, len, &cap);
		if (content)
			n = read_chunk(fd, content + len);
		if (content && n > 0)
			len += n;
	}
	if (content && n < 0)
	{
		free(content);
		return (NULL);
	}
	return (content);
}

/*
** Fills game->lines with the file split on '\n', empty lines included.
*/
void	read_scene_lines(t_game *game, const char *path)
{
	int		fd;
	char	*content;

	if (!has_cub_extension(path))
		error_exit(game, "scene file must have the .cub extension");
	fd = open(path, O_RDONLY);
	if (fd < 0)
		error_exit(game, "cannot open scene file");
	content = read_file_content(fd);
	close(fd);
	if (!content)
		error_exit(game, "cannot read scene file (directory or binary?)");
	game->lines = split_lines(content);
	free(content);
	if (!game->lines)
		error_exit(game, "memory allocation failed");
}

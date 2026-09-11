/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_chars.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** These four predicates are the only code that assigns a meaning to a map
** character. Everything else (parsing, validation, later the engine) asks
** them instead of comparing against '0' or '1' directly, so that a bonus
** symbol (door, sprite...) is introduced by editing this file and
** MAP_CHARS only.
**
** is_map_char  : may appear anywhere in the map block
** is_spawn_char: player start, exactly one must exist
** is_walkable  : the player may stand here; such a cell must be enclosed
**                (its four neighbours exist and are not void)
** is_void      : outside of the level; a walkable cell may never touch it
*/
int	is_map_char(char c)
{
	return (c != '\0' && ft_strchr(MAP_CHARS, c) != NULL);
}

int	is_spawn_char(char c)
{
	return (c != '\0' && ft_strchr(SPAWN_CHARS, c) != NULL);
}

int	is_walkable(char c)
{
	return (c == '0' || is_spawn_char(c));
}

int	is_void(char c)
{
	return (c == ' ');
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/09 22:44:51 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Reads one decimal component at s[*i]: one to three digits, value 0..255.
** No sign, no spaces, no empty component ("220,,0" fails here).
*/
static int	parse_component(t_game *game, const char *s, size_t *i)
{
	int		value;
	size_t	digits;

	value = 0;
	digits = 0;
	while (ft_isdigit(s[*i]))
	{
		value = value * 10 + (s[*i] - '0');
		digits++;
		(*i)++;
	}
	if (digits == 0 || digits > 3 || value > 255)
		error_exit_line(game, "color component must be an integer in [0,255]",
			s);
	return (value);
}

static void	expect_comma(t_game *game, const char *s, size_t *i)
{
	if (s[*i] != ',')
		error_exit_line(game, "color must be written R,G,B", s);
	(*i)++;
}

/*
** value is exactly "R,G,B" (validated character by character, so leading
** or trailing commas and any extra field are rejected). The result is
** stored packed as 0x00RRGGBB, ready for put_pixel().
*/
void	set_color(t_game *game, int id, const char *value)
{
	size_t	i;
	int		r;
	int		g;
	int		b;

	i = 0;
	r = parse_component(game, value, &i);
	expect_comma(game, value, &i);
	g = parse_component(game, value, &i);
	expect_comma(game, value, &i);
	b = parse_component(game, value, &i);
	if (value[i] != '\0')
		error_exit_line(game, "color must be written R,G,B", value);
	if (id == EL_F)
		game->scene.floor_color = (r << 16) | (g << 8) | b;
	else
		game->scene.ceil_color = (r << 16) | (g << 8) | b;
}

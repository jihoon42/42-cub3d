/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform_linux.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:22:19 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** minilibx-linux: the display connection must be closed and the mlx
** context freed, otherwise valgrind reports the X11 structures as lost.
** (Compiled only on Linux; see platform_macos.c and the Makefile.)
*/
void	platform_release_mlx(void *mlx)
{
	mlx_destroy_display(mlx);
	free(mlx);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform_macos.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:22:22 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** minilibx_mms (macOS): there is no mlx_destroy_display and the context
** returned by mlx_init() is owned by the library, so nothing to release.
** (Compiled only on macOS; see platform_linux.c and the Makefile.)
*/
void	platform_release_mlx(void *mlx)
{
	(void)mlx;
}

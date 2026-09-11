/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:23:17 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEYS_H
# define KEYS_H

/*
** macOS (minilibx_mms, Metal). Key codes are macOS virtual key codes.
** Event numbers are the ones the mms version dispatches (2 key down,
** 3 key up, 17 window close); the mask argument is ignored on macOS.
** The Linux version of this file lives in includes/linux/keys.h;
** the Makefile picks one of the two directories with -I.
*/
# define KEY_ESC 53
# define KEY_W 13
# define KEY_A 0
# define KEY_S 1
# define KEY_D 2
# define KEY_LEFT 123
# define KEY_RIGHT 124

# define EV_KEY_PRESS 2
# define EV_KEY_RELEASE 3
# define EV_DESTROY 17

# define MASK_KEY_PRESS 0
# define MASK_KEY_RELEASE 0
# define MASK_DESTROY 0

#endif

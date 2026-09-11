/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 22:44:51 by jkim2             #+#    #+#             */
/*   Updated: 2026/09/11 14:23:14 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEYS_H
# define KEYS_H

/*
** Linux (minilibx-linux, X11). Key codes are X11 keysyms, events are X11
** event numbers and the mask is the matching X11 event mask
** (KeyPressMask = 1L<<0, KeyReleaseMask = 1L<<1, StructureNotifyMask =
** 1L<<17). The macOS version of this file lives in includes/macos/keys.h;
** the Makefile picks one of the two directories with -I.
*/
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

# define EV_KEY_PRESS 2
# define EV_KEY_RELEASE 3
# define EV_DESTROY 17

# define MASK_KEY_PRESS 1L
# define MASK_KEY_RELEASE 2L
# define MASK_DESTROY 131072L

#endif

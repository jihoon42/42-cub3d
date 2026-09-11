/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 07:53:39 by jkim2             #+#    #+#             */
/*   Updated: 2025/07/09 23:43:31 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t			i;
	size_t			little_len;
	const char		*hay;

	hay = big;
	if (*little == '\0')
		return ((char *)hay);
	little_len = ft_strlen(little);
	i = 0;
	while (i < len && big[i] != '\0')
	{
		if (i + little_len > len)
			break ;
		if (ft_strncmp(&big[i], little, little_len) == 0)
			return ((char *)(big + i));
		i++;
	}
	return (NULL);
}

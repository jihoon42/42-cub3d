/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 06:11:21 by jkim2             #+#    #+#             */
/*   Updated: 2025/07/09 23:43:31 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dlen;
	size_t	slen;
	size_t	i;
	size_t	j;

	slen = ft_strlen(src);
	i = 0;
	while (i < size && dst[i] != '\0')
		i++;
	dlen = i;
	if (dlen >= size)
		return (size + slen);
	j = 0;
	while (src[j] && (dlen + j + 1) < size)
	{
		dst[dlen + j] = src[j];
		j++;
	}
	if (dlen < size)
		dst[dlen + j] = '\0';
	return (dlen + slen);
}

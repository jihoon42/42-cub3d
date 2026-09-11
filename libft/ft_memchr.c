/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 07:42:28 by jkim2             #+#    #+#             */
/*   Updated: 2025/07/09 23:43:31 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *arr, int c, size_t n)
{
	size_t				i;
	const unsigned char	*ptr_arr;
	unsigned char		find_c;

	ptr_arr = (const unsigned char *)arr;
	find_c = (unsigned char)c;
	i = 0;
	while (i < n)
	{
		if (ptr_arr[i] == find_c)
			return ((void *)(ptr_arr + i));
		i++;
	}
	return (NULL);
}

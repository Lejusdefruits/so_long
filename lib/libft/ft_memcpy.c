/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:25:18 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:25:18 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>
#include <string.h>

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*ptr_from;
	unsigned char	*ptr_to;

	if (dst == src || n == 0)
		return (dst);
	i = 0;
	ptr_from = (unsigned char *)src;
	ptr_to = (unsigned char *)dst;
	while (i < n)
	{
		ptr_to[i] = ptr_from[i];
		i++;
	}
	return (dst);
}

// int	main(void)
// {
// 	char	src[] = "Hello World";
// 	char	dst[20];

// 	ft_memcpy(dst, src, 12);
// 	printf("Test 1: %s\n", dst);
// 	char	dst2[20] = "XXXXXXXXXXXX";
// 	ft_memcpy(dst2, src, 5);
// 	dst2[5] = '\0';
// 	printf("Test 2: %s\n", dst2);
// 	ft_memcpy(dst2, src, 0);
// 	printf("Test 3 (n=0): %s\n", dst2);

// 	return (0);
// }

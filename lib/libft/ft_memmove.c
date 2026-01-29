/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:47:22 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:47:22 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char	*s;
	unsigned char	*d;
	size_t			i;

	if (dst == src || len == 0)
		return (dst);
	i = 0;
	s = (unsigned char *)src;
	d = (unsigned char *)dst;
	if (s < d && d < s + len)
		i = len;
	if (s < d && d < s + len)
		while (i-- > 0)
			d[i] = s[i];
	else
	{
		while (i < len)
		{
			d[i] = s[i];
			i++;
		}
	}
	return (dst);
}

// int	main(void)
// {
// 	char	buf1[20] = "Hello World";
// 	char	buf2[20] = "ABCDEFGHIJ";

// 	ft_memmove(buf1 + 6, buf1, 5);
// 	printf("Test 1: %s\n", buf1);
// 	ft_memmove(buf2 + 2, buf2, 5);
// 	printf("Test 2: %s\n", buf2);
// 	ft_memmove(buf2, buf2, 0);
// 	printf("Test 3: %s\n", buf2);

// 	return (0);
// }

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:48:55 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:48:55 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	unsigned char	*a;
	unsigned char	*b;
	size_t			i;

	i = 0;
	a = (unsigned char *)s1;
	b = (unsigned char *)s2;
	while (i < n)
	{
		if (a[i] != b[i])
			return ((int)(a[i] - b[i]));
		i++;
	}
	return (0);
}

// int main(void)
// {
// 	unsigned char x1[] = {0x00,0x7F,0x80,0xFF};
// 	unsigned char x2[] = {0x00,0x7F,0x81,0xFF};
// 	unsigned char x3[] = {0x00,0x7F,0x80,0xFF};

// 	printf("cas1 identiques n=4 -> %d\n", ft_memcmp(x1, x3, 4));  // 0
// 	printf("cas2 diff au 3e octet -> %d\n", ft_memcmp(x1, x2, 4));
// 	printf("cas3 n=0 -> %d\n", ft_memcmp(x1, x2, 0));              // 0
// 	printf("cas4 diff 1er octet -> %d\n", ft_memcmp(x2, x1, 1));

// 	return 0;
// }

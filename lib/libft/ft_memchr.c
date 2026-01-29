/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:26:03 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:26:03 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	i = 0;
	ptr = (unsigned char *)s;
	c = (unsigned char)c;
	while (i < n)
	{
		if (c == ptr[i])
			return (ptr + i);
		i++;
	}
	return (NULL);
}

// int	main(void)
// {
// 	unsigned char	buf[] = { 'H','e','l','l','o', 0x00, 'W','o','r','l','d' };
// 	void			*p;

// 	p = ft_memchr(buf, 'l', 11);
// 	printf("test 1: cherche 'l' -> %s\n", p ? "found" : "NULL");
// 	p = ft_memchr(buf, '\0', 11);
// 	printf("test 2: cherche '\\0' -> %s\n", p ? "found" : "NULL");
// 	p = ft_memchr(buf, 'o', 4);
// 	printf("test 3: cherche 'o' dans 4 premiers -> %s\n", p ? "found" : "NULL");
// 	p = ft_memchr(buf, 'x', 11);
// 	printf("test 4: cherche 'x' -> %s\n", p ? "found" : "NULL");
// 	p = ft_memchr(buf, 'H', 0);
// 	printf("test 5: cherche 'H' avec n=0 -> %s\n", p ? "found" : "NULL");

// 	return (0);
// }

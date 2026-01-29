/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:45:08 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:45:08 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*ptr;
	unsigned char	uc;

	i = 0;
	uc = (unsigned char)c;
	ptr = (unsigned char *)s;
	while (i < n)
		ptr[i++] = uc;
	return (s);
}

// int	main(void)
// {
// 	char	buf[10] = "abcdefghi";

// 	ft_memset(buf, 'X', 5);
// 	printf("Test 1: %s\n", buf);
// 	ft_memset(buf, 0, 3);
// 	printf("Test 2: %s\n", buf + 3);
// 	ft_memset(buf, 'Z', 0);
// 	printf("Test 3: %s\n", buf + 3);

// 	return (0);
// }

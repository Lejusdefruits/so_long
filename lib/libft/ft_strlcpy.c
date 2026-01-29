/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:24:49 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:24:49 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;

	if (!dst || !src)
		return (0);
	i = 0;
	if (dstsize > 0)
	{
		while (src[i] && i < dstsize - 1)
		{
			dst[i] = src[i];
			i++;
		}
		dst[i] = '\0';
	}
	while (src[i])
		i++;
	return (i);
}

// int	main(void)
// {
// 	char	dst[10];
// 	size_t	ret;

// 	ret = ft_strlcpy(dst, "Hello", sizeof(dst));
// 	printf("Test 1: %s (ret = %zu)\n", dst, ret);

// 	ret = ft_strlcpy(dst, "1234567890", 5);
// 	printf("Test 2: %s (ret = %zu)\n", dst, ret);

// 	ret = ft_strlcpy(dst, "", sizeof(dst));
// 	printf("Test 3: %s (ret = %zu)\n", dst, ret);

// 	ret = ft_strlcpy(dst, "OK", 0);
// 	printf("Test 4: (size=0) ret = %zu\n", ret);

// 	return (0);
// }

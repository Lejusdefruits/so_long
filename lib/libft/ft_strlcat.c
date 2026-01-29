/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:20:11 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:20:11 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	ln_dst;
	size_t	ln_src;
	size_t	i;

	ln_dst = ft_strlen(dst);
	ln_src = ft_strlen(src);
	i = 0;
	if (size <= ln_dst)
		return (size + ln_src);
	while (src[i] && (ln_dst + i) < size - 1)
	{
		dst[ln_dst + i] = src[i];
		i++;
	}
	if (ln_dst + i < size)
		dst[ln_dst + i] = '\0';
	return (ln_dst + ln_src);
}

// size_t	ft_strlen(const char *s)
// {
// 	size_t	i;

// 	i = 0;
// 	while (s[i] != '\0')
// 	{
// 		i++;
// 	}
// 	return (i);
// }

// int	main(void)
// {
// 	char	dst[20] = "oui";
// 	const char	src[] = " oui aussi";
// 	size_t		res;

// 	res = ft_strlcat(dst, src, sizeof(dst));
// 	printf("Test 1: %s (ret = %zu)\n", dst, res);

// 	char	dst2[6] = "Hi";
// 	res = ft_strlcat(dst2, "There", sizeof(dst2));
// 	printf("Test 2: %s (ret = %zu)\n", dst2, res);

// 	char	dst3[5] = "ABC";
// 	res = ft_strlcat(dst3, "", sizeof(dst3));
// 	printf("Test 3: %s (ret = %zu)\n", dst3, res);

// 	return (0);
// }

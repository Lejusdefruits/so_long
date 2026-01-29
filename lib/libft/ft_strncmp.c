/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:27:32 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:27:32 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	if (n == 0)
		return (0);
	i = 0;
	while (i < n && s1[i] == s2[i])
	{
		if (s1[i] == '\0')
			return (0);
		i++;
	}
	if (i == n)
		return (0);
	return ((int)((unsigned char)s1[i] - (unsigned char)s2[i]));
}

// int	main(void)
// {
// 	printf("Test 1: %d\n", ft_strncmp("Hello", "Hello", 5));
// 	printf("Test 2: %d\n", ft_strncmp("Hello", "Hellp", 5));
// 	printf("Test 3: %d\n", ft_strncmp("Hellp", "Hello", 5));
// 	printf("Test 4: %d\n", ft_strncmp("Hello", "Hel", 5));
// 	printf("Test 5: %d\n", ft_strncmp("Hello", "World", 0));
// 	printf("Test 6: %d\n", ft_strncmp("abc", "abd", 2));

// 	return (0);
// }

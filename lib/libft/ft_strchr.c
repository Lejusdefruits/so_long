/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:44:24 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:44:24 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

char	*ft_strchr(const char *s, int c)
{
	char	ch;

	ch = (char)c;
	while (*s)
	{
		if (*s == ch)
			return ((char *)s);
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (NULL);
}

// int	main(void)
// {
// 	const char	*str = "Hello World";
// 	char		*p;

// 	p = ft_strchr(str, 'W');
// 	printf("Test 1: cherche 'W' -> %s\n", p ? p : "NULL");

// 	p = ft_strchr(str, 'o');
// 	printf("Test 2: cherche 'o' -> %s\n", p ? p : "NULL");

// 	p = ft_strchr(str, 'z');
// 	printf("Test 3: cherche 'z' -> %s\n", p ? p : "NULL");

// 	p = ft_strchr(str, '\0');
// 	printf("Test 4: cherche '\\0' -> %s\n", p ? "FIN DE CHAINE" : "NULL");

// 	return (0);
// }

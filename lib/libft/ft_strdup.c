/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:47:15 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 16:47:15 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>
#include <stdlib.h>

char	*ft_strdup(const char *s)
{
	size_t	len;
	size_t	i;
	char	*dup;

	len = ft_strlen(s);
	dup = (char *)malloc(len + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s[i];
		i++;
	}
	dup[len] = '\0';
	return (dup);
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
// 	char	*src = "Libft is caca";
// 	char	*dup;

// 	dup = ft_strdup(src);
// 	if (!dup)
// 	{
// 		printf("Allocation prout\n");
// 		return (1);
// 	}

// 	printf("Original : %s\n", src);
// 	printf("Copie    : %s\n", dup);
// 	if (dup != src)
// 		printf("OK\n");
// 	else
// 		printf("mm adresse\n");

// 	free(dup);
// 	return (0);
// }

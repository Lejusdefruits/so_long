/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:49:40 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:49:40 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len1;
	size_t	len2;
	size_t	i;
	ssize_t	j;
	char	*result;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	result = (char *)malloc(len1 + len2 + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (i < len1)
	{
		result[i] = s1[i];
		i++;
	}
	j = -1;
	while ((size_t)(++j) < len2)
		result[i + j] = s2[j];
	result[i + j] = '\0';
	return (result);
}

// int	main(void)
// {
// 	char	*s1 = "ab";
// 	char	*s2 = " cd";
// 	char	*joined;

// 	joined = ft_strjoin(s1, s2);
// 	if (joined)
// 	{
// 		write(1, joined, ft_strlen(joined));
// 		write(1, "\n", 1);
// 		free(joined);
// 	}
// 	return (0);
// }

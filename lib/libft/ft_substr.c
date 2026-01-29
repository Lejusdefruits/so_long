/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:56:04 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 16:56:04 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	slen;
	size_t	take;
	char	*dst;
	ssize_t	i;

	slen = ft_strlen(s);
	if (start >= slen)
	{
		dst = (char *)malloc(1);
		if (!dst)
			return (NULL);
		return (dst[0] = '\0', dst);
	}
	if (len > slen - start)
		take = slen - start;
	else
		take = len;
	dst = (char *)malloc(take + 1);
	if (!dst)
		return (NULL);
	i = -1;
	while ((size_t)(++i) < take)
		dst[i] = s[start + i];
	dst[take] = '\0';
	return (dst);
}

// int main(void)
// {
// 	char *tab = ft_substr("azertyuiop", 4, 10);
// 	int i = 0;
// 	printf("%s\n", tab);
// 	free(tab);
// 	return 0;
// }

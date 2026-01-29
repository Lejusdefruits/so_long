/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:27:41 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:27:41 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *hay, const char *ndl, size_t len)
{
	size_t	i;
	size_t	j;

	if (ndl[0] == '\0')
		return ((char *)hay);
	i = 0;
	while (hay[i] != '\0' && i < len)
	{
		j = 0;
		while (ndl[j] && hay[i + j] == ndl[j] && (i + j) < len)
			j++;
		if (ndl[j] == '\0')
			return ((char *)&hay[i]);
		i++;
	}
	return (NULL);
}

// static void show(const char *title,
//const char *hay, const char *ndl, size_t len)
// {
// 	char *p = ft_strnstr(hay, ndl, len);
// 	printf("%s\n", title);
// 	printf("  hay=\"%s\"\n  ndl=\"%s\"\n  len=%zu\n", hay, ndl, len);
// 	if (p) printf("  -> FOUND at offset %td, result=\"%s\"\n\n",
// 				p - hay, p);
// 	else	printf("  -> NULL\n\n");
// }

// int main(void)
// {
// 	show("case1 basic hit", "lorem ipsum", "ips", 11);
// 	show("case2 window too small", "lorem ipsum", "ips", 5);
// 	show("case3 needle empty", "abc", "", 0);
// 	show("case4 edge at end", "abcde", "de", 5);
// 	show("case5 edge too short", "abcde", "de",  4);
// 	show("case6 no occur", "aaaaa", "b", 5);
// 	show("case7 repeat pattern", "abababc", "ababc", 7);
// 	show("case8 early NUL in hay", "a", "b",   5);

// 	return (0);
// }

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:28:00 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:28:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	*last;
	char	ch;

	last = NULL;
	ch = (char)c;
	while (*s)
	{
		if (*s == ch)
			last = (char *)s;
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (last);
}

// static void	show(const char *s, int c)
// {
// 	char *p = ft_strrchr(s, c);
// 	if (c == '\0')
// 		printf("s=\"%s\", c='\\0' -> tail=\"%s\"\n", s, p ? p : "(null)");
// 	else if (p)
// 		printf("s=\"%s\", c='%c'  -> FOUND at offset %td, tail=\"%s\"\n", s,
// 			(char)c, p - s, p);
// 	else
// 		printf("s=\"%s\", c='%c'  -> NULL\n", s, (char)c);
// }

// int	main(void)
// {
// 	show("tripouille", 't' + 256);
// 	show("Hello, world!", 'H');
// 	show("Hello, world!", '!');
// 	show("Hello, world!", 'x');
// 	show("Hello, world!", '\0');
// 	show("", '\0');
// 	show("aaa", 'a');
// 	return (0);
// }

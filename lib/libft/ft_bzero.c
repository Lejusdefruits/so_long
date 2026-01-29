/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:49:26 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 16:49:26 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	i = 0;
	ptr = (unsigned char *)s;
	while (i < n)
	{
		ptr[i] = 0;
		i++;
	}
}

// void	main()
// {
// 	char	a[] = "caca";
// 	char	b[] = "pipi";

// 	ft_bzero(a, 2);
// 	ft_bzero(b, 2);
// 	write(1, a + 2, 2);
// 	write(1, b + 2, 2);
// }

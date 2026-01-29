/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:51:30 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:51:30 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	*ft_calloc(size_t count, size_t size)
{
	size_t	total;
	void	*ptr;

	if (count == 0 || size == 0 || (size != 0 && count > SIZE_MAX / size))
		return (NULL);
	total = count * size;
	ptr = malloc(total);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, total);
	return (ptr);
}

// int	main(void)
// {
// 	char	*a;
// 	char	*b;

// 	a = ft_calloc(5, sizeof(char));
// 	b = ft_calloc(5, sizeof(char));
// 	if (!a || !b)
// 		return (1);

// 	a[0] = 'c';
// 	a[1] = 'a';
// 	a[2] = 'c';
// 	a[3] = 'a';

// 	b[0] = 'p';
// 	b[1] = 'i';
// 	b[2] = 'p';
// 	b[3] = 'i';

// 	write(1, a, 4);
// 	write(1, "\n", 1);
// 	write(1, b, 4);
// 	write(1, "\n", 1);

// 	free(a);
// 	free(b);
// }

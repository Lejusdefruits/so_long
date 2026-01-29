/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:52:31 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:52:31 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

static int	count_digits(long long n)
{
	int	len;

	if (n == 0)
		return (1);
	len = 0;
	while (n > 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static char	*fill_str(char *str, long long n, int len, int sign)
{
	str[len] = '\0';
	if (n == 0)
		str[--len] = '0';
	while (n > 0)
	{
		str[--len] = (n % 10) + '0';
		n /= 10;
	}
	if (sign)
		str[0] = '-';
	return (str);
}

char	*ft_itoa(int n)
{
	long long	nb;
	int			sign;
	int			len;
	char		*res;

	nb = (long long)n;
	sign = (nb < 0);
	if (sign)
		nb = -nb;
	len = count_digits(nb) + sign;
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	return (fill_str(res, nb, len, sign));
}

// int	main(void)
// {
// 	char	*str;

// 	str = ft_itoa(0);
// 	printf("n = 0\t\t-> %s\n", str);
// 	free(str);

// 	str = ft_itoa(42);
// 	printf("n = 42\t\t-> %s\n", str);
// 	free(str);

// 	str = ft_itoa(-42);
// 	printf("n = -42\t\t-> %s\n", str);
// 	free(str);

// 	str = ft_itoa(2147483647);
// 	printf("n = INT_MAX\t-> %s\n", str);
// 	free(str);

// 	str = ft_itoa(-2147483648);
// 	printf("n = INT_MIN\t-> %s\n", str);
// 	free(str);

// 	return (0);
// }

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:20:39 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:20:39 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_fd(int n, int fd)
{
	long	nb;
	int		sign;
	char	reste;

	nb = n;
	sign = 1;
	if (nb == 0)
	{
		reste = '0';
		(void)write(fd, &reste, 1);
		return ;
	}
	if (nb < 0)
	{
		sign = -1;
		nb *= sign;
		(void)write(fd, "-", 1);
	}
	if (nb > 9)
		ft_putnbr_fd((int)(nb / 10), fd);
	reste = '0' + (nb % 10);
	(void)write(fd, &reste, 1);
}

// static void nl(int fd) { char c = '\n'; (void)write(fd, &c, 1); }

// int main(void)
// {
// 	ft_putnbr_fd(0, 1); nl(1);
// 	ft_putnbr_fd(5, 1); nl(1);
// 	ft_putnbr_fd(42, 1); nl(1);
// 	ft_putnbr_fd(-42, 1); nl(1);
// 	ft_putnbr_fd(INT_MAX, 1); nl(1);
// 	ft_putnbr_fd(INT_MIN, 1); nl(1);
// 	ft_putnbr_fd(-123456, 2);      nl(2);

// 	return 0;
// }

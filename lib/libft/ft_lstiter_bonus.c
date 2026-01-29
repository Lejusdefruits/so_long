/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:02:27 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:02:27 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!f)
		return ;
	while (lst)
	{
		f(lst->content);
		lst = lst->next;
	}
}

// int	main(void)
// {
// 	t_list  *a = ft_lstnew("1");
// 	t_list  *b = ft_lstnew("2");
// 	t_list  *c = ft_lstnew("3");
// 	a->next = b;
// 	b->next = c;
// 	printf("avant iter: ");
// 	print_list(a);
// 	ft_lstiter(a, to_upper_inplace);
// 	printf("apres iter: ");
// 	print_list(a);
// 	free(a);
// 	free(b);
// 	free(c);
// 	return (0);
// }

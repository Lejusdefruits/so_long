/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:04:36 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:04:36 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

// int     main(void)
// {
// 	t_list  *a = ft_lstnew("A");
// 	t_list  *b = ft_lstnew("B");
// 	t_list  *c = ft_lstnew("C");
// 	a->next = b;
// 	b->next = c;

// 	t_list *last = ft_lstlast(a);
// 	if (last)
// 		printf("last content = %s (attendu C)\n", (char *)last->content);

// 	free(a);
// 	free(b);
// 	free(c);
// 	return (0);
// }

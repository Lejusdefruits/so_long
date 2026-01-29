/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:00:46 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:00:46 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (new == NULL)
		return ;
	new->next = (*lst);
	(*lst) = new;
	return ;
}

// void main()
// {
// 	t_list	*test = ft_lstnew("s");
// 	printf("%s\n", (char *)(test->content));
// 	ft_lstadd_front(&test, ft_lstnew("a"));
// 	printf("%s\n", (char *)(test->content));
// 	printf("%s\n", (char *)(test->next->content));
// }

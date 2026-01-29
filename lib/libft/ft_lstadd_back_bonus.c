/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:00:33 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:00:33 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	if (!new)
		return ;
	if (!lst || !*lst)
	{
		if (lst)
		{
			*lst = new;
			return ;
		}
	}
	ft_lstlast(*lst)->next = new;
}

// static void print_list(t_list *lst)
// {
//         while (lst)
//         {
//             printf("[%s]", (char *)lst->content);
//             if (lst->next)
//                 printf(" -> ");
//             lst = lst->next;
//         }
//         printf("\n");
// }

// int     main(void)
// {
//         t_list *list = NULL;

//         ft_lstadd_back(&list, ft_lstnew("1"));
//         ft_lstadd_back(&list, ft_lstnew("2"));
//         ft_lstadd_back(&list, ft_lstnew("3"));

//         print_list(list);

//         while (list)
//         {
//                 t_list *tmp = list->next;
//                 free(list);
//                 list = tmp;
//         }
//         return (0);
// }

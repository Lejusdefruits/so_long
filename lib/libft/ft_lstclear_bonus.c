/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:01:25 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:01:25 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*cur;
	t_list	*next;

	if (!lst)
		return ;
	cur = *lst;
	while (cur)
	{
		next = cur->next;
		if (del)
			del(cur->content);
		free(cur);
		cur = next;
	}
	*lst = NULL;
}

// int     main(void)
// {
//     t_list  *list = NULL;

//     char *a = malloc(4); a[0]='A'; a[1]=0;
//     char *b = malloc(4); b[0]='B'; b[1]=0;
//     char *c = malloc(4); c[0]='C'; c[1]=0;

//     t_list *na = ft_lstnew(a);
//     t_list *nb = ft_lstnew(b);
//     t_list *nc = ft_lstnew(c);

//     na->next = nb;
//     nb->next = nc;
//     list = na;

//     printf("on clear\n");
//     ft_lstclear(&list, my_del);

//     printf("apres clear: list=%p\n", (void *)list);
//     return (0);
// }

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:04:24 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:04:24 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	if (!lst)
		return ;
	if (del)
		del(lst->content);
	free(lst);
}

// int     main(void)
// {
//     char    *dyn = malloc(6);
//     t_list  *n;
//     dyn[0]='t'; dyn[1]='r'; dyn[2]='a'; dyn[3]='s'; dyn[4]='h'; dyn[5]='\0';
//     n = ft_lstnew(dyn);
//     printf("avant delone: %s\n", (char *)n->content);

//     ft_lstdelone(n, my_del);

//     printf("apres delone: node libere\n");
//     return (0);
// }

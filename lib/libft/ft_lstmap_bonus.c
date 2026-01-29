/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:03:55 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:03:55 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_lst;
	t_list	*new_node;
	void	*new_content;

	if (!lst || !f)
		return (NULL);
	new_lst = NULL;
	while (lst)
	{
		new_content = f(lst->content);
		if (!new_content)
			return (free(new_content), ft_lstclear(&new_lst, del), NULL);
		new_node = ft_lstnew(new_content);
		if (!new_node)
			return (free(new_content), ft_lstclear(&new_lst, del), NULL);
		ft_lstadd_back(&new_lst, new_node);
		lst = lst->next;
	}
	return (new_lst);
}

// static void del(void *p)
// {
//         free(p);
// }

// static void *dup_upper(void *p)
// {
//         char    *src = (char *)p;
//         char    *dup;
//         int     i = 0;
//         int len = 0;
//         while (src[len])
//                 len++;
//         dup = malloc(len + 1);
//         if (!dup)
//                 return (NULL);
//         while (src[i])
//         {
//                 if (src[i] >= 'a' && src[i] <= 'z')
//                         dup[i] = src[i] - 32;
//                 else
//                         dup[i] = src[i];
//                 i++;
//         }
//         dup[i] = '\0';
//         return (dup);
// }

// static void print_list(t_list *lst, const char *label)
// {
//         printf("%s: ", label);
//         while (lst)
//         {
//                 printf("[%s]", (char *)lst->content);
//                 if (lst->next)
//                         printf(" -> ");
//                 lst = lst->next;
//         }
//         printf("\n");
// }

// int     main(void)
// {
//         t_list  *orig = NULL;
//         t_list  *mapped;
//         ft_lstadd_back(&orig, ft_lstnew("salut"));
//         ft_lstadd_back(&orig, ft_lstnew("toi"));
//         ft_lstadd_back(&orig, ft_lstnew("bg"));
//         print_list(orig, "original");
//         mapped = ft_lstmap(orig, dup_upper, del);
//         print_list(mapped, "mapped");
//         ft_lstclear(&orig, NULL);
//         ft_lstclear(&mapped, del);
//         return (0);
// }

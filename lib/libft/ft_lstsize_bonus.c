/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:03:17 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 18:03:17 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int				i;
	struct s_list	*tmp;

	i = 0;
	tmp = lst;
	if (lst == NULL)
		return (0);
	while (tmp != NULL)
	{
		i++;
		tmp = tmp->next;
	}
	return (i);
}

/* void main()
{
	t_list	*test = ft_lstnew("s");
	printf("%s\n", (char *)(test->content));
	ft_lstadd_front(&test, ft_lstnew("a"));
	printf("%s\n", (char *)(test->content));
	printf("%s\n", (char *)(test->next->content));
	printf("%d\n", ft_lstsize(test));
} */

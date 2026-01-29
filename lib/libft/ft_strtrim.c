/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:12:37 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/15 17:12:37 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	is_set(char const *set, char c)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	len;

	len = ft_strlen(s1);
	if (len == 0)
		return (ft_substr(s1, 0, 0));
	start = 0;
	while (start < len && is_set(set, s1[start]))
		start++;
	if (start == len)
		return (ft_substr(s1, 0, 0));
	end = len - 1;
	while (end > start && is_set(set, s1[end]))
		end--;
	return (ft_substr(s1, (unsigned int)start, end - start + 1));
}

// int main(void)
// {
// 	char *tab = ft_strtrim("qqqqqqqqqqqqqqqabcdefdqqgggggggggg", "qgd");
// 	int i = 0;
// 	printf("%s\n", tab);
// 	free(tab);
// 	return 0;
// }

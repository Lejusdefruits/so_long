/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lejusdefruits <lejusdefruits@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:02:40 by lejusdefrui       #+#    #+#             */
/*   Updated: 2025/10/15 16:02:40 by lejusdefrui      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

static size_t	count_words(char const *s, char c)
{
	size_t	i;
	size_t	count;
	int		in_word;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i])
	{
		if (!(s[i] == c) && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (s[i] == c)
			in_word = 0;
		i++;
	}
	return (count);
}

static char	*dup_word(char const *s, size_t start, size_t end)
{
	size_t	len;
	size_t	i;
	char	*word;

	len = end - start;
	word = (char *)malloc(len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = s[start + i];
		i++;
	}
	word[len] = '\0';
	return (word);
}

static void	*free_all(char **tab, size_t filled)
{
	size_t	i;

	i = 0;
	while (i < filled)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (NULL);
}

static int	fill_split(char **res, char const *s, char c, size_t n_words)
{
	size_t	i;
	size_t	k;
	size_t	start;

	i = 0;
	k = 0;
	while (s[i] && k < n_words)
	{
		while (s[i] && s[i] == c)
			i++;
		if (!s[i])
			break ;
		start = i;
		while (s[i] && !(s[i] == c))
			i++;
		res[k] = dup_word(s, start, i);
		if (!res[k])
			return ((free_all(res, k)), 0);
		k++;
	}
	res[k] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	size_t	n_words;
	char	**res;

	if (!s)
		return (NULL);
	n_words = count_words(s, c);
	res = (char **)malloc((n_words + 1) * sizeof(char *));
	if (!res)
		return (NULL);
	if (!fill_split(res, s, c, n_words))
		return (NULL);
	return (res);
}

// void	main()
// {
// 	char	*test = " je qsx iuqhe iua	 euyga	erzo uig	";
// 	char	**result;
// 	int		i = 0;

// 	result = ft_split(test, ' ');
// 	while(result[i])
// 	{
// 		printf("%s\n", result[i]);
// 		i++;
// 	}
// }

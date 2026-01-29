/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lejusdefruits <lejusdefruits@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 18:33:10 by aandreo           #+#    #+#             */
/*   Updated: 2025/10/20 15:58:34 by lejusdefrui      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

ssize_t	ft_len_tochar(const char *s, char c)
{
	ssize_t	i;

	if (!s)
		return (-1);
	i = 0;
	while (s[i])
	{
		if (s[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

//size_t	ft_strlen(const char *s)
//{
//	size_t	i;
//
//	if (!s)
//		return (0);
//	i = 0;
//	while (s[i])
//		i++;
//	return (i);
//}
//
//char	*ft_substr(char const *s, size_t start, size_t len)
//{
//	size_t	sl;
//	int		i;
//	char	*r;
//
//	if (!s)
//		return (NULL);
//	sl = ft_strlen(s);
//	if (start >= sl)
//	{
//		r = (char *)malloc(1);
//		if (!r)
//			return (NULL);
//		r[0] = '\0';
//		return (r);
//	}
//	if (len > sl - start)
//		len = sl - start;
//	r = (char *)malloc(len + 1);
//	if (!r)
//		return (NULL);
//	i = -1;
//	while ((size_t)++i < len)
//		r[i] = s[start + i];
//	r[i] = '\0';
//	return (r);
//}

//char	*ft_strjoin(char const *s1, char const *s2)
//{
//	size_t	l1;
//	size_t	l2;
//	int		i;
//	char	*r;
//
//	if (!s1 && !s2)
//		return (NULL);
//	l1 = ft_strlen(s1);
//	l2 = ft_strlen(s2);
//	r = (char *)malloc(l1 + l2 + 1);
//	if (!r)
//		return (NULL);
//	i = -1;
//	while ((size_t)++i < l1)
//		r[i] = s1[i];
//	i = -1;
//	while ((size_t)++i < l2)
//		r[l1 + i] = s2[i];
//	r[l1 + l2] = '\0';
//	return (r);
//}

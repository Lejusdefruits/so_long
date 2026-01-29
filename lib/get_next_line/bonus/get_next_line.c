/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lejusdefruits <lejusdefruits@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 18:33:07 by aandreo           #+#    #+#             */
/*   Updated: 2025/10/22 18:20:27 by lejusdefrui      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char **slot)
{
	ssize_t	idx;
	char	*line;
	char	*rest;
	size_t	sl;

	if (!*slot)
		return (NULL);
	idx = ft_len_tochar(*slot, '\n');
	if (idx < 0)
		return (NULL);
	line = ft_substr(*slot, 0, (size_t)(idx + 1));
	if (!line)
		return (NULL);
	sl = ft_strlen(*slot);
	rest = ft_substr(*slot, (size_t)(idx + 1), sl - (size_t)(idx + 1));
	free(*slot);
	*slot = rest;
	return (line);
}

static char	*flush_slot(char **slot)
{
	char	*line;

	if (!*slot || !**slot)
	{
		free(*slot);
		*slot = NULL;
		return (NULL);
	}
	line = *slot;
	*slot = NULL;
	return (line);
}

static int	a pend_buf(char **slot, char const *buf)
{
	char	*tmp;

	if (*slot == NULL)
		tmp = ft_strjoin("", buf);
	else
		tmp = ft_strjoin(*slot, buf);
	free(*slot);
	*slot = tmp;
	if (!*slot)
		return (0);
	return (1);
}

static char	*read_loop(int fd, char **slot, char *buf, ssize_t *pn)
{
	char	*line;

	while (1)
	{
		*pn = read(fd, buf, BUFFER_SIZE);
		if (*pn <= 0)
			return (NULL);
		buf[*pn] = '\0';
		if (!append_buf(slot, buf))
		{
			*pn = -1;
			return (NULL);
		}
		line = extract_line(slot);
		if (line)
			return (line);
	}
}

char	*get_next_line(int fd)
{
	static char	*stash[MAX_FD];
	char		*buf;
	ssize_t		n;
	char		*line;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	buf = (char *)malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	if (stash[fd])
		line = extract_line(&stash[fd]);
	if (stash[fd] && line)
		return (free(buf), line);
	line = read_loop(fd, &stash[fd], buf, &n);
	if (line)
		return (free(buf), line);
	if (n < 0)
		return (free(stash[fd]), stash[fd] = NULL, free(buf), NULL);
	line = flush_slot(&stash[fd]);
	return (free(buf), line);
}

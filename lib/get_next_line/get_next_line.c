/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lejusdefruits <lejusdefruits@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 18:33:07 by aandreo           #+#    #+#             */
/*   Updated: 2025/10/20 17:47:07 by lejusdefrui      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*stash;

static char	*extract_line(char **stash)
{
	ssize_t	idx;
	char	*line;
	char	*rest;
	size_t	sl;

	if (!*stash)
		return (NULL);
	idx = ft_len_tochar(*stash, '\n');
	if (idx < 0)
		return (NULL);
	line = ft_substr(*stash, 0, (size_t)(idx + 1));
	if (!line)
		return (NULL);
	sl = ft_strlen(*stash);
	rest = ft_substr(*stash, (size_t)(idx + 1), sl - (size_t)(idx + 1));
	free(*stash);
	*stash = rest;
	return (line);
}

static char	*flush_stash(char **stash)
{
	char	*line;

	if (!*stash || !**stash)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	line = *stash;
	*stash = NULL;
	return (line);
}

static int	append_buf(char **stash, char const *buf)
{
	char	*tmp;

	if (*stash == NULL)
		tmp = ft_strjoin("", buf);
	else
		tmp = ft_strjoin(*stash, buf);
	free(*stash);
	*stash = tmp;
	if (!*stash)
		return (0);
	return (1);
}

static char	*read_loop(int fd, char **stash, char *buf, ssize_t *pn)
{
	char	*line;

	while (1)
	{
		*pn = read(fd, buf, BUFFER_SIZE);
		if (*pn <= 0)
			return (NULL);
		buf[*pn] = '\0';
		if (!append_buf(stash, buf))
		{
			*pn = -1;
			return (NULL);
		}
		line = extract_line(stash);
		if (line)
			return (line);
	}
}

char	*get_next_line(int fd)
{
	char		*buf;
	ssize_t		n;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buf = (char *)malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	if (stash)
		line = extract_line(&stash);
	if (stash && line)
		return (free(buf), line);
	line = read_loop(fd, &stash, buf, &n);
	if (line)
		return (free(buf), line);
	if (n < 0)
	{
		free(stash);
		stash = NULL;
		return (free(buf), NULL);
	}
	line = flush_stash(&stash);
	return (free(buf), line);
}

void	gnl_clear(void)
{
	if (stash)
		free(stash);
	stash = NULL;
}

// int	main(void)
// {
// 	char	*line;
// 	int	file = open("test.txt", O_RDONLY);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	line = get_next_line(file);
// 	printf("%s\n", line);
// 	free(line);
// 	close(file);
// 	return (0);
// }

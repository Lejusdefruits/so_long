/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_read.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 08:34:06 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/06 07:08:54 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	strip_char(char *line, char to_remove)
{
	int	src;
	int	dst;

	if (!line)
		return ;
	src = 0;
	dst = 0;
	while (line[src])
	{
		if (line[src] != to_remove)
			line[dst++] = line[src];
		src++;
	}
	line[dst] = '\0';
}

int	get_file_height(char *path)
{
	int		fd;
	char	*line;
	int		height;

	if (!path)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	height = 0;
	line = get_next_line(fd);
	while (line)
	{
		free(line);
		height++;
		line = get_next_line(fd);
	}
	close(fd);
	if (height == 0)
		return (-1);
	return (height);
}

void	free_grid(char ***grid, int i)
{
	int	j;

	if (!*grid)
		return ;
	j = 0;
	while (j < i)
	{
		if ((*grid)[j])
			free((*grid)[j]);
		j++;
	}
	free(*grid);
}

static int	read_line_into_grid(int fd, char **line_out)
{
	*line_out = get_next_line(fd);
	if (!*line_out)
		return (0);
	if ((*line_out)[ft_strlen(*line_out) - 1] == '\n')
		(*line_out)[ft_strlen(*line_out) - 1] = '\0';
	strip_char(*line_out, ',');
	return (1);
}

int	read_file(char *path, char ***grid, int *height, int *width)
{
	int		i;
	int		fd;

	*height = get_file_height(path);
	if (*height == -1)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	*grid = ft_calloc(sizeof(char *) * (*height + 1), 1);
	if (!*grid)
		return (close(fd), 0);
	i = 0;
	while (i < *height)
	{
		if (!read_line_into_grid(fd, &(*grid)[i]))
			return (free_grid(grid, i), close(fd), 0);
		i++;
	}
	close(fd);
	if (width)
		*width = (*height > 0 && (*grid)[0]) * ft_strlen((*grid)[0]);
	return (1);
}

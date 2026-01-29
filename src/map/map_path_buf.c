/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_buf.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_path_buf		g_path_buf;
const int		g_path_dx[4] = {1, 0, -1, 0};
const int		g_path_dy[4] = {0, -1, 0, 1};

static int	alloc_path_buf(t_path_buf *buf, int size)
{
	free(buf->queue);
	free(buf->prev);
	free(buf->visited);
	buf->queue = malloc(sizeof(int) * size);
	buf->prev = malloc(sizeof(int) * size);
	buf->visited = malloc(sizeof(int) * size);
	if (!buf->queue || !buf->prev || !buf->visited)
		return (free(buf->queue), free(buf->prev),
			free(buf->visited), 0);
	buf->size = size;
	return (1);
}

int	ensure_path_buf(t_game *game, t_path_buf *buf)
{
	int	size;

	if (!game || !game->map)
		return (0);
	size = game->map->width * game->map->height;
	if (size <= 0)
		return (0);
	if (buf->size != size)
	{
		if (!alloc_path_buf(buf, size))
			return (0);
		buf->width = game->map->width;
		buf->height = game->map->height;
		buf->stamp = 0;
	}
	if (buf->stamp == INT_MAX)
	{
		ft_bzero(buf->visited, sizeof(int) * buf->size);
		buf->stamp = 1;
	}
	else
		buf->stamp++;
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_bfs_check.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 22:11:20 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_walkable(char tile)
{
	return (tile == '0' || tile == 'C' || tile == 'E' || tile == 'P');
}

static int	init_bfs(t_game *game, t_bfs_state *bfs)
{
	int	size;
	int	i;

	size = game->map->width * game->map->height;
	bfs->queue = malloc(sizeof(t_point) * size);
	bfs->visited = malloc(sizeof(int) * size);
	if (!bfs->queue || !bfs->visited)
		return (free(bfs->queue), free(bfs->visited), 0);
	i = 0;
	while (i < size)
		bfs->visited[i++] = 0;
	bfs->head = 0;
	bfs->tail = 0;
	bfs->found_collect = 0;
	bfs->found_exit = 0;
	return (1);
}

static void	explore_neighbors(t_game *game, t_point current, t_bfs_state *bfs)
{
	int	i;
	int	nx;
	int	ny;
	int	idx;

	i = 0;
	while (i < 4)
	{
		nx = current.x + (i == 0) - (i == 1);
		ny = current.y + (i == 2) - (i == 3);
		idx = ny * game->map->width + nx;
		if (in_bounds(nx, ny, game->map->width, game->map->height)
			&& is_walkable(game->map->map_grid[ny][nx]) && !bfs->visited[idx])
		{
			bfs->visited[idx] = 1;
			bfs->queue[bfs->tail++] = point_new(nx, ny);
		}
		i++;
	}
}

int	check_path(t_game *game, int collectible_count)
{
	t_bfs_state	bfs;
	t_point		current;

	if (!init_bfs(game, &bfs))
		return (0);
	bfs.queue[bfs.tail++] = game->map->spawn_point;
	bfs.visited[game->map->spawn_point.y * game->map->width
		+ game->map->spawn_point.x] = 1;
	while (bfs.head < bfs.tail)
	{
		current = bfs.queue[bfs.head++];
		if (game->map->map_grid[current.y][current.x] == 'C')
			bfs.found_collect++;
		if (game->map->map_grid[current.y][current.x] == 'E')
			bfs.found_exit = 1;
		explore_neighbors(game, current, &bfs);
	}
	free(bfs.queue);
	free(bfs.visited);
	return (bfs.found_collect == collectible_count && bfs.found_exit);
}

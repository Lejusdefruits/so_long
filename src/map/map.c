/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 16:59:57 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 23:59:03 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_border_tile(t_game *game, int x, int y)
{
	return (x == 0 || y == 0 || x == game->map->width - 1
		|| y == game->map->height - 1);
}

static int	validate_row(t_game *game, int row, int *collectible_count)
{
	size_t	row_len;
	int		j;
	char	*line;

	line = game->map->map_grid[row];
	row_len = ft_strlen(line);
	if ((int)row_len != game->map->width)
		return (0);
	j = 0;
	while (line[j])
	{
		if (line[j] != '0' && line[j] != '1' && line[j] != 'P'
			&& line[j] != 'C' && line[j] != 'E')
			return (0);
		if (line[j] == 'C')
			(*collectible_count)++;
		j++;
	}
	return (1);
}

static int	handle_tile(t_game *game, int x, int y, int *cpe)
{
	if (is_border_tile(game, x, y) && game->map->map_grid[y][x] != '1')
	{
		return (0);
	}
	if (game->map->map_grid[y][x] == 'P')
	{
		game->map->spawn_point = point_new(x, y);
		cpe[1]++;
	}
	else if (game->map->map_grid[y][x] == 'C')
		cpe[0]++;
	else if (game->map->map_grid[y][x] == 'E')
	{
		game->map->exit = point_new(x, y);
		cpe[2]++;
	}
	return (1);
}

int	get_map_data(t_game *game)
{
	int	cpe[3];
	int	i;
	int	j;

	cpe[0] = 0;
	cpe[1] = 0;
	cpe[2] = 0;
	i = 0;
	while (game->map->map_grid[i])
	{
		j = 0;
		while (game->map->map_grid[i][j])
		{
			if (!handle_tile(game, j, i, cpe))
				return (0);
			j++;
		}
		i++;
	}
	return (cpe[1] == 1 && cpe[0] > 0 && cpe[2] == 1);
}

int	parse_map(t_game *game)
{
	int	i;
	int	collectible_count;

	if (!game || !game->map || !game->map->map_grid)
		return (0);
	i = 0;
	collectible_count = 0;
	while (game->map->map_grid[i])
	{
		if (!validate_row(game, i, &collectible_count))
			return (0);
		i++;
	}
	return (check_path(game, collectible_count));
}

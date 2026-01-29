/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 01:25:48 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 16:49:12 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	clamp_layer_count(int count)
{
	if (count <= 0)
		return (0);
	if (count > 6)
		return (6);
	return (count);
}

static int	load_map_files(t_game *game, char *map_path)
{
	int		status;
	char	*path;
	int		h;
	int		w;

	path = ft_strjoin(map_path, "ber/map.ber");
	if (!path)
		return (0);
	status = read_file(path, &game->map->map_grid, &game->map->height,
			&game->map->width);
	free(path);
	if (!status)
		return (0);
	path = ft_strjoin(map_path, "ber/actions.txt");
	if (!path)
		return (0);
	status = read_file(path, &game->map->actions, &h, &w);
	free(path);
	return (status);
}

int	init_map(t_game *game)
{
	int	lc;

	lc = clamp_layer_count(count_xpm_files(game->map->map_path));
	if (lc <= 0)
		return (0);
	game->map->nb_layers = lc;
	if (!load_map_files(game, game->map->map_path))
		return (0);
	return (1);
}

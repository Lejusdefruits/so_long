/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:40:12 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/08 15:40:12 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	update_row(char *row, int row_idx, t_point feet)
{
	int	j;

	j = 0;
	while (row[j])
	{
		if (feet.x == j && feet.y == row_idx && row[j] == '0')
			row[j] = 'P';
		else if (row[j] == 'P' && (feet.x != j || feet.y != row_idx))
			row[j] = '0';
		j++;
	}
}

static char	*append_line(char *buffer, char *line)
{
	char	*with_nl;
	char	*joined;

	with_nl = ft_strjoin(line, "\n");
	if (!with_nl)
		return (free(buffer), NULL);
	joined = ft_strjoin(buffer, with_nl);
	free(buffer);
	free(with_nl);
	return (joined);
}

int	update_ber(t_game *game, t_entity *player, char *path)
{
	int		i;
	char	*buffer;
	t_point	feet;

	buffer = ft_strdup("");
	if (!buffer)
		return (0);
	feet.x = player->pos.x + 6;
	feet.y = player->pos.y + FRAME_HEIGHT - (FRAME_HEIGHT / 6);
	i = 0;
	while (game->map->map_grid[i])
	{
		update_row(game->map->map_grid[i], i,
			point_new(feet.x / FRAME_WIDTH, feet.y / FRAME_WIDTH));
		buffer = append_line(buffer, game->map->map_grid[i]);
		if (!buffer)
			return (0);
		i++;
	}
	write_file(path, buffer);
	free(buffer);
	return (1);
}

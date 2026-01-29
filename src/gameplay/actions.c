/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 09:12:17 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	update_door_swap(t_game *game, long now);
int		try_swap_door(t_game *game, t_entity *player, long now);
int		try_pickup_badge(t_game *game, t_entity *player);
char	*scan_actions(t_game *game, t_entity *player,
			t_point player_pos, char *map_path);

static long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

static int	handle_swap_and_badge(t_game *game, t_entity *player,
		long now, char *map_path)
{
	if (try_swap_door(game, player, now))
		return (update_ber(game, player, map_path), 1);
	if (try_pickup_badge(game, player))
		return (update_ber(game, player, map_path), 1);
	return (0);
}

char	*actions(t_game *game, t_entity *player, t_point player_pos)
{
	char	*map_path;
	char	*res;
	long	now;

	if (!game->map || !game->map->actions)
		return (NULL);
	now = now_ms();
	update_door_swap(game, now);
	map_path = ft_strjoin(game->map->map_path, "ber/map.ber");
	if (!map_path)
		return (NULL);
	if (handle_swap_and_badge(game, player, now, map_path))
		return (free(map_path), NULL);
	res = scan_actions(game, player, player_pos, map_path);
	update_ber(game, player, map_path);
	free(map_path);
	return (res);
}

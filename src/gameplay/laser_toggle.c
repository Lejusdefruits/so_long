/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   laser_toggle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 00:00:30 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/08 00:00:30 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_entity	*find_laser_pair(t_game *game, t_entity *entity)
{
	t_entity	*candidate;
	int			i;
	int			need_off;

	if (!game || !game->map || !game->map->entity || !entity || !entity->name)
		return (NULL);
	need_off = is_laser(entity->name);
	if (!need_off && !is_laser_off(entity->name))
		return (NULL);
	i = 0;
	while (i < game->map->nb_entity)
	{
		candidate = game->map->entity[i];
		if (candidate && candidate != entity && candidate->name
			&& candidate->pos.x == entity->pos.x
			&& candidate->pos.y == entity->pos.y)
		{
			if ((need_off && is_laser_off(candidate->name))
				|| (!need_off && is_laser(candidate->name)))
				return (candidate);
		}
		i++;
	}
	return (NULL);
}

static int	should_turn_on(int idx, int phase, int pattern)
{
	int	result;

	if (pattern == 0)
		result = ((idx + phase) % 2) == 0;
	else if (pattern == 1)
		result = ((idx % 3) == phase);
	else
		result = ((idx + phase) % 3) == 0;
	return (result);
}

static void	enforce_max_on(t_game *game, int *on_count)
{
	int			i;
	t_entity	*off;
	t_entity	**list;
	int			count;

	if (!game || !game->map || !game->map->entity)
		return ;
	list = game->map->entity;
	count = game->map->nb_entity;
	i = 0;
	while (i < count && *on_count > 5)
	{
		if (list[i] && list[i]->visible && is_laser(list[i]->name))
		{
			off = find_laser_pair(game, list[i]);
			list[i]->visible = 0;
			if (off)
				off->visible = 1;
			(*on_count)--;
		}
		i++;
	}
}

static void	apply_pattern(t_game *game, int phase, int pattern, int *on_count)
{
	int			i;
	int			pair_idx;
	t_entity	*on;
	t_entity	*off;
	int			should_on;

	*on_count = 0;
	pair_idx = 0;
	i = -1;
	while (++i < game->map->nb_entity)
	{
		on = game->map->entity[i];
		if (!on || !is_laser(on->name))
			continue ;
		off = find_laser_pair(game, on);
		if (!off)
			continue ;
		should_on = should_turn_on(pair_idx, phase, pattern);
		on->visible = should_on;
		off->visible = !should_on;
		*on_count += should_on;
		pair_idx++;
	}
}

void	update_lasers(t_game *game, long now)
{
	static long	last_toggle = 0;
	static int	phase = 0;
	static int	pattern = 0;
	int			on_count;

	if (!game || !game->map || !game->map->entity)
		return ;
	if (last_toggle != 0 && now - last_toggle < 2000)
		return ;
	last_toggle = now;
	phase ^= 1;
	if (phase == 0)
		pattern = (pattern + 1) % 3;
	on_count = 0;
	apply_pattern(game, phase, pattern, &on_count);
	enforce_max_on(game, &on_count);
}

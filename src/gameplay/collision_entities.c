/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision_entities.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 00:46:26 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 11:22:38 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	entity_collision(t_entity *entity, t_rect feet)
{
	int		offset;
	t_rect	box;

	if (!entity || !entity->colls || !entity->visible)
		return (0);
	offset = 0;
	if (!is_in("pnj", entity->name))
		offset = 30;
	box = rect_new(entity->pos.x, entity->pos.y + offset,
			entity_frame_width(entity), entity_frame_height(entity) - offset);
	if (box.width <= 0 || box.height <= 0)
		return (0);
	return (rects_intersect(box, feet));
}

static t_entity	*nearest_guard(t_game *game, t_point pos)
{
	int			i;
	t_entity	*best;
	long		best_dist;
	long		dist;

	if (!game || !game->map || !game->map->entity)
		return (NULL);
	best = NULL;
	best_dist = LONG_MAX;
	i = -1;
	while (++i < game->map->nb_entity)
	{
		if (game->map->entity[i] && game->map->entity[i]->visible
			&& is_guard(game->map->entity[i]->name))
		{
			dist = abs(game->map->entity[i]->pos.x - pos.x)
				+ abs(game->map->entity[i]->pos.y - pos.y);
			if (dist < best_dist)
			{
				best_dist = dist;
				best = game->map->entity[i];
			}
		}
	}
	return (best);
}

static int	detector_detects_player(t_game *game, t_entity *e, t_rect feet)
{
	if (is_guard(e->name))
		return (guard_detects_player(game, e, feet));
	if (is_laser(e->name))
		return (laser_detects_player(e, feet));
	return (0);
}

static int	on_detector_hit(t_game *game, t_entity *e)
{
	t_entity	*guard;

	if (is_guard(e->name) && game->jokond_hidden)
	{
		game->movement_locked = 1;
		game->chasing_guard = e;
		return (1);
	}
	if (is_laser(e->name))
	{
		guard = nearest_guard(game, game->player->pos);
		if (guard)
		{
			game->movement_locked = 1;
			game->chasing_guard = guard;
			return (1);
		}
	}
	if (game->jokond_hidden)
		return (schedule_respawn(game), 1);
	return (perform_respawn(game));
}

int	entities_collide(t_game *game, t_rect feet)
{
	int			i;
	t_entity	*e;

	if (!game || !game->map || !game->map->entity)
		return (0);
	i = 0;
	while (i < game->map->nb_entity)
	{
		e = game->map->entity[i];
		if (e && e->visible && e->name
			&& (is_guard(e->name) || is_laser(e->name))
			&& detector_detects_player(game, e, feet))
			return (on_detector_hit(game, e));
		if (entity_collision(e, feet))
			return (1);
		i++;
	}
	return (0);
}

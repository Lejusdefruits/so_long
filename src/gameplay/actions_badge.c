/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_badge.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static t_rect	badge_feet_rect(t_entity *player)
{
	int	x;
	int	y;

	x = player->pos.x + (FRAME_WIDTH - 12) / 2;
	y = player->pos.y + FRAME_HEIGHT - FRAME_HEIGHT / 6;
	return (rect_new(x, y, FRAME_WIDTH - 12, FRAME_HEIGHT / 6));
}

static int	collect_badge(t_game *game, t_rect feet)
{
	int			i;
	t_entity	*e;
	t_rect		box;

	i = 0;
	while (i < game->map->nb_entity)
	{
		e = game->map->entity[i];
		if (e && e->visible && e->name && is_in(e->name, "badge"))
		{
			box = rect_new(e->pos.x, e->pos.y,
					entity_frame_width(e), entity_frame_height(e));
			if (rects_intersect(feet, box))
				return (e->visible = 0, 1);
		}
		i++;
	}
	return (0);
}

int	try_pickup_badge(t_game *game, t_entity *player)
{
	t_rect	feet;

	if (!game || !player || !game->map || !game->map->entity)
		return (0);
	if (game->badge_collected || !game->keys[KEY_ENTER_IDX])
		return (0);
	feet = badge_feet_rect(player);
	if (!collect_badge(game, feet))
		return (0);
	game->badge_collected = 1;
	game->keys[KEY_ENTER_IDX] = 0;
	return (1);
}

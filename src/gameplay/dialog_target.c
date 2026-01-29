/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_target.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const int	g_dx[4] = {1, 0, -1, 0};
static const int	g_dy[4] = {0, -1, 0, 1};

static t_rect	dialog_interact_rect(t_entity *player)
{
	int		dir;
	t_point	pos;
	int		w;
	int		h;

	dir = (player->facing_dir % 24) / 6;
	w = FRAME_WIDTH;
	h = FRAME_HEIGHT / 2;
	pos.x = player->pos.x + (FRAME_WIDTH / 2)
		+ g_dx[dir] * (FRAME_WIDTH / 2);
	pos.y = player->pos.y + (FRAME_HEIGHT / 2)
		+ g_dy[dir] * (FRAME_HEIGHT / 3);
	return (rect_new(pos.x - (w / 2), pos.y - (h / 2), w, h));
}

static t_entity	*find_entity_tag(t_game *game, t_rect area, const char *tag)
{
	int			i;
	t_entity	*e;
	t_rect		box;

	if (!game || !game->map || !game->map->entity)
		return (NULL);
	i = 0;
	while (i < game->map->nb_entity)
	{
		e = game->map->entity[i];
		if (e && e->visible && e->name && is_in(e->name, tag))
		{
			box = rect_new(e->pos.x, e->pos.y,
					entity_frame_width(e), entity_frame_height(e));
			if (rects_intersect(area, box))
				return (e);
		}
		i++;
	}
	return (NULL);
}

t_entity	*find_dialog_target(t_game *game, t_entity *player)
{
	t_rect		area;
	t_entity	*target;

	if (!game || !player)
		return (NULL);
	area = dialog_interact_rect(player);
	target = find_entity_tag(game, area, "dialog");
	if (target)
		return (target);
	return (find_entity_tag(game, area, "pnj"));
}

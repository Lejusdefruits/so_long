/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guard_detection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 23:56:49 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 23:56:49 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static t_rect	guard_view_rect(t_entity *e)
{
	int	dir;
	int	h;
	int	foot_y;
	int	len;

	dir = (e->facing_dir % 24) / 6;
	h = entity_frame_height(e);
	foot_y = e->pos.y + h - FRAME_WIDTH / 2;
	len = FRAME_WIDTH * 5;
	if (dir == 0)
		return (rect_new(e->pos.x + entity_frame_width(e),
				foot_y - FRAME_WIDTH / 2, len, FRAME_WIDTH));
	if (dir == 2)
		return (rect_new(e->pos.x - len, foot_y - FRAME_WIDTH / 2,
				len, FRAME_WIDTH));
	if (dir == 1)
		return (rect_new(e->pos.x + entity_frame_width(e) / 2
				- FRAME_WIDTH / 2, e->pos.y - len, FRAME_WIDTH, len));
	return (rect_new(e->pos.x + entity_frame_width(e) / 2
			- FRAME_WIDTH / 2, e->pos.y + h, FRAME_WIDTH, len));
}

int	is_guard(const char *name)
{
	return (name && is_in(name, "sec"));
}

static int	jokond_hidden(t_game *game)
{
	if (!game)
		return (0);
	return (game->jokond_hidden);
}

static int	guard_is_nox(t_entity *guard)
{
	if (!guard || !guard->name)
		return (0);
	return (ft_strncmp(guard->name, "pnj_sec13", 10) == 0);
}

int	guard_detects_player(t_game *game, t_entity *guard, t_rect feet)
{
	int			offset;
	t_rect		body;

	if (!jokond_hidden(game) || guard_is_nox(guard))
		return (0);
	if (rects_intersect(guard_view_rect(guard), feet))
		return (1);
	offset = 0;
	if (!is_in("pnj", guard->name))
		offset = 30;
	body = rect_new(guard->pos.x, guard->pos.y + offset,
			entity_frame_width(guard), entity_frame_height(guard) - offset);
	return (body.width > 0 && body.height > 0 && rects_intersect(body, feet));
}

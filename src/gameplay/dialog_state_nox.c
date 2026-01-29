/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_state_nox.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_auto_dialog_nox(t_entity *target)
{
	size_t	len;

	if (!target || !target->name)
		return (0);
	len = ft_strlen("pnj_sec13");
	return (ft_strncmp(target->name, "pnj_sec13", len + 1) == 0);
}

t_entity	*find_nox(t_game *game)
{
	int			i;
	t_entity	*e;

	if (!game || !game->map || !game->map->entity)
		return (NULL);
	i = 0;
	while (i < game->map->nb_entity)
	{
		e = game->map->entity[i];
		if (e && e->visible && is_auto_dialog_nox(e))
			return (e);
		i++;
	}
	return (NULL);
}

static t_rect	player_feet_rect(t_entity *player)
{
	const int	f_w = FRAME_WIDTH - 12;
	const int	f_h = FRAME_HEIGHT / 6;
	const int	f_x = player->pos.x + (FRAME_WIDTH - 12) / 2;
	const int	f_y = player->pos.y + FRAME_HEIGHT - FRAME_HEIGHT / 6;

	return (rect_new(f_x, f_y, f_w, f_h));
}

static t_rect	nox_detect_rect(t_entity *nox)
{
	int	dir;
	int	h;
	int	foot_y;
	int	len;
	int	thickness;

	dir = (nox->facing_dir % 24) / 6;
	h = entity_frame_height(nox);
	foot_y = nox->pos.y + h - FRAME_WIDTH / 2;
	len = FRAME_WIDTH * 3;
	thickness = FRAME_WIDTH / 3;
	if (thickness < 10)
		thickness = 10;
	if (dir == 0)
		return (rect_new(nox->pos.x + entity_frame_width(nox),
				foot_y - thickness / 2, len, thickness));
	if (dir == 2)
		return (rect_new(nox->pos.x - len, foot_y - thickness / 2,
				len, thickness));
	if (dir == 1)
		return (rect_new(nox->pos.x + entity_frame_width(nox) / 2
				- thickness / 2, nox->pos.y - len, thickness, len));
	return (rect_new(nox->pos.x + entity_frame_width(nox) / 2
			- thickness / 2, nox->pos.y + h, thickness, len));
}

int	nox_detects_player(t_entity *nox, t_entity *player)
{
	return (rects_intersect(nox_detect_rect(nox), player_feet_rect(player)));
}

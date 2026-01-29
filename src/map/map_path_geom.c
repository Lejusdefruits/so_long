/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_geom.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_rect	entity_hitbox(t_entity *e, int x, int y)
{
	t_rect	r;
	int		size[4];

	size[0] = entity_frame_width(e);
	size[1] = entity_frame_height(e);
	size[2] = size[0] - 12;
	if (size[2] <= 0)
		size[2] = size[0];
	size[3] = size[1] / 6;
	if (size[3] <= 0)
		size[3] = size[1];
	r.x = x + (size[0] - size[2]) / 2;
	r.y = y + size[1] - size[3];
	r.width = size[2];
	r.height = size[3];
	return (r);
}

static int	tiles_blocked(t_game *game, t_rect hit)
{
	int	tx;
	int	ty;
	int	end_x;
	int	end_y;

	end_x = (hit.x + hit.width - 1) / FRAME_WIDTH;
	end_y = (hit.y + hit.height - 1) / FRAME_WIDTH;
	ty = hit.y / FRAME_WIDTH - 1;
	while (++ty <= end_y)
	{
		tx = hit.x / FRAME_WIDTH - 1;
		while (++tx <= end_x)
			if (!in_bounds(tx, ty, game->map->width, game->map->height)
				|| game->map->map_grid[ty][tx] == '1')
				return (1);
	}
	return (0);
}

int	entity_can_stand(t_game *game, t_entity *e, int x, int y)
{
	t_rect	hit;

	if (!game || !game->map || !e)
		return (0);
	hit = entity_hitbox(e, x, y);
	return (!tiles_blocked(game, hit));
}

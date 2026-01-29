/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_wander_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 10:30:00 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 10:30:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static t_rect	build_hitbox(t_entity *e, int x, int y)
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

static int	collides_with_entities(t_game *game, t_entity *e, t_rect hit)
{
	int			i;
	t_rect		target;
	t_entity	*current;

	i = 0;
	while (i < game->map->nb_entity)
	{
		current = game->map->entity[i];
		if (current && current != e && current->visible && current->colls
			&& current->name && is_in(current->name, "pnj")
			&& !is_in(current->name, "sec"))
		{
			target = build_hitbox(current, current->pos.x, current->pos.y);
			if (rects_intersect(hit, target))
				return (1);
		}
		i++;
	}
	return (0);
}

static int	player_collision(t_game *game, t_entity *e, t_rect hit)
{
	t_rect	target;

	if (!game->player || game->player == e)
		return (0);
	target = build_hitbox(game->player, game->player->pos.x,
			game->player->pos.y);
	if (hit.x >= target.x + target.width || hit.x + hit.width <= target.x
		|| hit.y >= target.y + target.height
		|| hit.y + hit.height <= target.y)
		return (0);
	return (1);
}

int	can_walk(t_game *game, t_entity *e, int nx, int ny)
{
	t_rect	hit;

	if (!game || !game->map)
		return (1);
	hit = build_hitbox(e, nx, ny);
	if (tiles_blocked(game, hit))
		return (0);
	if (game->map->entity && collides_with_entities(game, e, hit))
		return (0);
	if (player_collision(game, e, hit))
		return (0);
	return (1);
}

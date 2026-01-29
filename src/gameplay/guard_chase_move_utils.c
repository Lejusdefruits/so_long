/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guard_chase_move_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	update_guard_facing(t_entity *guard, int step_x, int step_y)
{
	if (step_x > 0)
		guard->facing_dir = RUN_RIGHT;
	else if (step_x < 0)
		guard->facing_dir = RUN_LEFT;
	else if (step_y < 0)
		guard->facing_dir = RUN_UP;
	else
		guard->facing_dir = RUN_DOWN;
}

static t_rect	guard_hit_from_pos(t_entity *guard, int nx, int ny)
{
	int	size[4];

	size[0] = entity_frame_width(guard);
	size[1] = entity_frame_height(guard);
	size[2] = size[0] - 12;
	if (size[2] <= 0)
		size[2] = size[0];
	size[3] = size[1] / 6;
	if (size[3] <= 0)
		size[3] = size[1];
	return (rect_new(nx + (size[0] - size[2]) / 2,
			ny + size[1] - size[3], size[2], size[3]));
}

int	guard_can_move(t_game *game, t_entity *guard, int nx, int ny)
{
	t_rect	hit;
	int		tile[4];

	if (!game || !game->map)
		return (1);
	hit = guard_hit_from_pos(guard, nx, ny);
	tile[2] = (hit.x + hit.width - 1) / FRAME_WIDTH;
	tile[3] = (hit.y + hit.height - 1) / FRAME_WIDTH;
	tile[1] = hit.y / FRAME_WIDTH - 1;
	while (++tile[1] <= tile[3])
	{
		tile[0] = hit.x / FRAME_WIDTH - 1;
		while (++tile[0] <= tile[2])
			if (!in_bounds(tile[0], tile[1], game->map->width,
					game->map->height)
				|| game->map->map_grid[tile[1]][tile[0]] == '1')
				return (0);
	}
	return (1);
}

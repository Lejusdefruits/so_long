/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 19:35:03 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 04:59:57 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	entities_collide(t_game *game, t_rect feet);

int	bridge(t_entity *player, int new_x, int new_y)
{
	t_rect	r[4];
	t_point	pos;

	r[0] = rect_new(36, 667, 375, 10);
	r[1] = rect_new(36, 822, 400, 100);
	r[2] = rect_new(28, 572, 20, 576);
	r[3] = rect_new(302, 572, 20, 576);
	pos = point_new(new_x, new_y);
	if (player->up_layer == -1 && (point_in_rect(pos, r[0])
			|| point_in_rect(pos, r[1])))
		return (1);
	if (player->up_layer == 1 && (point_in_rect(pos, r[2])
			|| point_in_rect(pos, r[3])))
		return (1);
	return (0);
}

static int	check_tile_collision(t_game *game, int tile_x, int tile_y)
{
	if (!in_bounds(tile_x, tile_y, game->map->width, game->map->height))
		return (1);
	if (game->map->map_grid[tile_y][tile_x] == '1')
		return (1);
	return (0);
}

static int	hitbox_collides(t_game *game, t_rect hitbox)
{
	int	t[2];
	int	end[2];

	if (!game || !game->map || !game->map->map_grid)
		return (1);
	if (hitbox.x < 0 || hitbox.y < 0)
		return (1);
	t[1] = hitbox.y / FRAME_WIDTH;
	end[0] = (hitbox.x + hitbox.width - 1) / FRAME_WIDTH;
	end[1] = (hitbox.y + hitbox.height - 1) / FRAME_WIDTH;
	while (t[1] <= end[1])
	{
		t[0] = hitbox.x / FRAME_WIDTH;
		while (t[0] <= end[0])
		{
			if (check_tile_collision(game, t[0], t[1]))
				return (1);
			t[0]++;
		}
		t[1]++;
	}
	return (0);
}

int	collide(t_game *game, t_entity *player, int new_x, int new_y)
{
	const int	f_w = FRAME_WIDTH - 12;
	const int	f_h = FRAME_HEIGHT / 6;
	const int	f_x = new_x + (FRAME_WIDTH - f_w) / 2;
	const int	f_y = new_y + FRAME_HEIGHT - f_h;
	t_rect		feet;

	feet = rect_new(f_x, f_y, f_w, f_h);
	if (hitbox_collides(game, feet))
		return (1);
	if (entities_collide(game, feet))
		return (1);
	if (is_in(game->map->map_path, "main"))
		return (bridge(player, new_x, new_y));
	return (0);
}

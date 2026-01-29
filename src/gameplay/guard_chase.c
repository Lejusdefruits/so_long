/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guard_chase.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:10:41 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/09 12:10:41 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_guard_step(t_game *game, t_entity *guard, t_entity *player);

static t_rect	guard_hitbox(t_entity *guard)
{
	int	offset;

	offset = 0;
	if (!is_in("pnj", guard->name))
		offset = 30;
	return (rect_new(guard->pos.x, guard->pos.y + offset,
			entity_frame_width(guard), entity_frame_height(guard) - offset));
}

static t_rect	player_body_hitbox(t_entity *player)
{
	return (rect_new(player->pos.x, player->pos.y,
			entity_frame_width(player), entity_frame_height(player)));
}

void	update_guard_chase(t_game *game, long now)
{
	t_rect	player_hit;

	(void)now;
	if (!game || !game->chasing_guard || !game->player)
		return ;
	if (!game->chasing_guard->visible)
	{
		game->chasing_guard = NULL;
		game->movement_locked = 0;
		return ;
	}
	player_hit = player_body_hitbox(game->player);
	if (rects_intersect(guard_hitbox(game->chasing_guard), player_hit))
	{
		game->chasing_guard = NULL;
		schedule_respawn(game);
		return ;
	}
	move_guard_step(game, game->chasing_guard, game->player);
	player_hit = player_body_hitbox(game->player);
	if (rects_intersect(guard_hitbox(game->chasing_guard), player_hit))
	{
		game->chasing_guard = NULL;
		schedule_respawn(game);
	}
}

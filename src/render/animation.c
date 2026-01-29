/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:23:40 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 02:36:40 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	animate_entity(t_entity *entity)
{
	entity->frame_counter++;
	if (entity->frame_counter >= 5)
	{
		entity->current_frame = (entity->current_frame + 1) % NB_FRAME;
		entity->frame_counter = 0;
	}
}

static void	update_idle_direction(t_entity *player)
{
	if (player->facing_dir == RUN_UP)
		player->facing_dir = IDLE_UP;
	else if (player->facing_dir == RUN_DOWN)
		player->facing_dir = IDLE_DOWN;
	else if (player->facing_dir == RUN_LEFT)
		player->facing_dir = IDLE_LEFT;
	else if (player->facing_dir == RUN_RIGHT)
		player->facing_dir = IDLE_RIGHT;
}

static int	is_moving(t_game *game)
{
	return ((game->keys[KEY_UP_IDX] && !game->keys[KEY_DOWN_IDX])
		|| (game->keys[KEY_DOWN_IDX] && !game->keys[KEY_UP_IDX])
		|| (game->keys[KEY_LEFT_IDX] && !game->keys[KEY_RIGHT_IDX])
		|| (game->keys[KEY_RIGHT_IDX] && !game->keys[KEY_LEFT_IDX]));
}

void	update_player_direction(t_entity *player, t_game *game)
{
	if (!game || !player)
		return ;
	if (game->dialog.active)
	{
		update_idle_direction(player);
		animate_entity(player);
		return ;
	}
	if (game->keys[KEY_UP_IDX] && !game->keys[KEY_DOWN_IDX])
		player->facing_dir = RUN_UP;
	else if (game->keys[KEY_DOWN_IDX] && !game->keys[KEY_UP_IDX])
		player->facing_dir = RUN_DOWN;
	else if (game->keys[KEY_LEFT_IDX] && !game->keys[KEY_RIGHT_IDX])
		player->facing_dir = RUN_LEFT;
	else if (game->keys[KEY_RIGHT_IDX] && !game->keys[KEY_LEFT_IDX])
		player->facing_dir = RUN_RIGHT;
	if (!is_moving(game))
		update_idle_direction(player);
	animate_entity(player);
}

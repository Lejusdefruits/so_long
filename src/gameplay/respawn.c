/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   respawn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 16:58:12 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/08 16:58:12 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	reset_jokond(t_game *game)
{
	if (!game)
		return ;
	game->jokond_hidden = 0;
	set_entity_visibility(game, "jokond", 1);
}

void	schedule_respawn(t_game *game)
{
	if (!game)
		return ;
	reset_dialog(game);
	game->pending_respawn = 1;
	game->is_paused = 1;
	game->movement_locked = 1;
	game->keys[KEY_ENTER_IDX] = 0;
	show_game_over_overlay(game);
}

int	perform_respawn(t_game *game)
{
	if (!game || !game->player)
		return (0);
	if (!restore_maps_from_backup())
		return (0);
	reset_jokond(game);
	game->pending_respawn = 0;
	game->show_game_over = 0;
	game->is_paused = 0;
	game->movement_locked = 0;
	game->chasing_guard = NULL;
	hide_game_over_overlay(game);
	return (change_map(game, game->player, "main", 0));
}

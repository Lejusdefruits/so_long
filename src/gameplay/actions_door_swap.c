/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_door_swap.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	reset_door_swap(t_game *game)
{
	if (!game)
		return ;
	game->door_swap_until = 0;
	game->door_swap_map = NULL;
	game->door_swap_from = NULL;
	game->door_swap_to = NULL;
}

void	update_door_swap(t_game *game, long now)
{
	if (!game || !game->door_swap_until)
		return ;
	if (game->door_swap_map != game->map)
		return (reset_door_swap(game));
	if (now < game->door_swap_until)
		return ;
	if (game->door_swap_from)
		game->door_swap_from->visible = 1;
	if (game->door_swap_to)
		game->door_swap_to->visible = 0;
	reset_door_swap(game);
}

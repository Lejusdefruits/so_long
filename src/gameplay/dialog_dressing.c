/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_dressing.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	dialog_update_dressing(t_game *game, const char *option)
{
	const char	*target;

	if (!game || !game->dressing_pending || !option || !game->player)
		return ;
	if (ft_strncmp(option, "Oui", 4) == 0)
	{
		if (game->player_costume_on)
			target = "player";
		else
			target = "player_sec";
		if (set_entity_sprite(game, game->player, target))
			game->player_costume_on = !game->player_costume_on;
	}
	game->dressing_pending = 0;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_dressing.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**build_dressing_lines(int costume_on)
{
	char	**lines;

	lines = ft_calloc(sizeof(char *) * 3, 1);
	if (!lines)
		return (NULL);
	if (costume_on)
		lines[0] = ft_strdup("pnj:Retirer le costume ?");
	else
		lines[0] = ft_strdup("pnj:Mettre un costume ?");
	lines[1] = ft_strdup("choice:Oui>pnj:D'accord.;Non>pnj:Comme tu veux.");
	if (!lines[0] || !lines[1])
		return (free_split_array(lines), NULL);
	return (lines);
}

int	handle_dressing_action(t_game *game, t_entity *player)
{
	char	**lines;

	if (!game || !player)
		return (0);
	if (game->dialog.active)
		return (1);
	lines = build_dressing_lines(game->player_costume_on);
	if (!lines)
		return (0);
	if (!dialog_open(game, player, lines))
	{
		free_split_array(lines);
		return (0);
	}
	game->dressing_pending = 1;
	game->keys[KEY_ENTER_IDX] = 0;
	return (1);
}

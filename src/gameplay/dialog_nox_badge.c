/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_nox_badge.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**build_nox_badge_lines(void)
{
	char	**lines;

	lines = ft_calloc(sizeof(char *) * 3, 1);
	if (!lines)
		return (NULL);
	lines[0] = ft_strdup("Nox>pnj:Tu n as rien a faire la.");
	lines[1] = ft_strdup("Nox>pnj:Je reprends le badge.");
	if (!lines[0] || !lines[1])
		return (free_split_array(lines), NULL);
	return (lines);
}

static int	is_nox_dialog(t_game *game)
{
	if (!game || !game->dialog.source || !game->dialog.source->name)
		return (0);
	return (ft_strncmp(game->dialog.source->name, "pnj_sec13", 10) == 0);
}

static int	is_badge_refusal(const char *option)
{
	if (!option)
		return (0);
	return (ft_strncmp(option, "Je le garde", 11) == 0);
}

void	dialog_update_nox_badge_refusal(t_game *game, const char *option)
{
	if (!is_nox_dialog(game))
		return ;
	if (!game->badge_collected || !is_badge_refusal(option))
		return ;
	game->badge_collected = 0;
	game->nox_badge_fail = 1;
}

int	start_nox_badge_dialog(t_game *game, t_entity *nox)
{
	char	**lines;

	if (!game || !nox)
		return (0);
	if (game->dialog.active)
		return (1);
	lines = build_nox_badge_lines();
	if (!lines)
		return (0);
	if (!dialog_open(game, nox, lines))
	{
		free_split_array(lines);
		return (0);
	}
	game->badge_collected = 0;
	game->nox_badge_fail = 1;
	game->keys[KEY_ENTER_IDX] = 0;
	return (1);
}

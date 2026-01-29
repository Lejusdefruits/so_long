/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_guard_colleague.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**build_guard_colleague_lines(void)
{
	char	**lines;

	lines = ft_calloc(sizeof(char *) * 3, 1);
	if (!lines)
		return (NULL);
	lines[0] = ft_strdup("Garde>pnj:Ah, un nouveau collegue ?");
	lines[1] = ft_strdup("Garde>pnj:Bienvenue.");
	if (!lines[0] || !lines[1])
		return (free_split_array(lines), NULL);
	return (lines);
}

int	start_guard_colleague_dialog(t_game *game, t_entity *guard)
{
	char	**lines;

	if (!game || !guard)
		return (0);
	if (game->dialog.active)
		return (1);
	lines = build_guard_colleague_lines();
	if (!lines)
		return (0);
	if (!dialog_open(game, guard, lines))
	{
		free_split_array(lines);
		return (0);
	}
	game->keys[KEY_ENTER_IDX] = 0;
	return (1);
}

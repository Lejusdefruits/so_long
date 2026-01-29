/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_choice.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	update_choice_keys(t_game *game, t_dialog *d)
{
	if (game->keys[KEY_LEFT_IDX] || game->keys[KEY_UP_IDX])
	{
		d->choice_idx = 0;
		game->keys[KEY_LEFT_IDX] = 0;
		game->keys[KEY_UP_IDX] = 0;
	}
	if (game->keys[KEY_RIGHT_IDX] || game->keys[KEY_DOWN_IDX])
	{
		d->choice_idx = 1;
		game->keys[KEY_RIGHT_IDX] = 0;
		game->keys[KEY_DOWN_IDX] = 0;
	}
}

static void	apply_choice_on_enter(t_game *game, t_dialog *d,
		t_dialog_choice *choice)
{
	if (!game->keys[KEY_ENTER_IDX])
		return ;
	game->keys[KEY_ENTER_IDX] = 0;
	if (d->choice_idx == 0)
		dialog_apply_choice(game, choice->left, choice->left_resp);
	else
		dialog_apply_choice(game, choice->right, choice->right_resp);
}

int	dialog_handle_choice(t_game *game)
{
	t_dialog		*d;
	char			*line;
	t_dialog_choice	choice;

	if (!game)
		return (0);
	d = &game->dialog;
	if (!d->active || !d->lines)
		return (0);
	line = d->lines[d->line_idx];
	if (!line)
		return (0);
	if (!dialog_choice_parse(line, &choice))
	{
		d->choice_idx = 0;
		return (0);
	}
	update_choice_keys(game, d);
	apply_choice_on_enter(game, d, &choice);
	return (1);
}

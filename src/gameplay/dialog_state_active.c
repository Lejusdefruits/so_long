/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_state_active.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	dialog_tick(t_game *game)
{
	struct timeval	tv;
	char			*line;
	const char		*text;
	long			now;
	int				len;

	if (!game->dialog.active || !game->dialog.lines)
		return ;
	line = game->dialog.lines[game->dialog.line_idx];
	if (!line)
		return ;
	if (dialog_choice_split(line, NULL, NULL))
		return ;
	text = dialog_line_text(line, NULL);
	len = ft_strlen(text);
	if (game->dialog.char_idx >= len)
		return ;
	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	if (now - game->dialog.last_tick < DIALOG_CHAR_DELAY)
		return ;
	game->dialog.last_tick = now;
	game->dialog.char_idx++;
}

static void	dialog_advance(t_game *game)
{
	char	*line;
	int		len;

	if (!game->dialog.lines)
		return ;
	line = game->dialog.lines[game->dialog.line_idx];
	if (!line)
	{
		reset_dialog(game);
		return ;
	}
	len = ft_strlen(dialog_line_text(line, NULL));
	if (game->dialog.char_idx < len)
	{
		game->dialog.char_idx = len;
		return ;
	}
	game->dialog.line_idx++;
	game->dialog.char_idx = 0;
	if (!game->dialog.lines[game->dialog.line_idx])
		reset_dialog(game);
}

int	dialog_handle_active(t_game *game)
{
	if (!game)
		return (0);
	if (dialog_handle_choice(game))
		return (1);
	dialog_tick(game);
	if (game->keys[KEY_ENTER_IDX])
		return (game->keys[KEY_ENTER_IDX] = 0,
			dialog_advance(game), 1);
	return (1);
}

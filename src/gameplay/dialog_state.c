/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_state.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int			dialog_handle_active(t_game *game);
t_entity	*find_nox(t_game *game);
int			nox_detects_player(t_entity *nox, t_entity *player);
static int	dialog_start(t_game *game, t_entity *target);
int			start_nox_badge_dialog(t_game *game, t_entity *nox);
int			start_guard_colleague_dialog(t_game *game, t_entity *guard);

static int	try_auto_dialog(t_game *game, t_entity *player)
{
	t_entity	*nox;
	int			in_range;
	static int	auto_lock;

	nox = find_nox(game);
	in_range = (nox && nox_detects_player(nox, player));
	if (!in_range)
		auto_lock = 0;
	if (in_range && !auto_lock && dialog_start(game, nox))
	{
		auto_lock = 1;
		game->keys[KEY_ENTER_IDX] = 0;
		return (1);
	}
	return (0);
}

int	dialog_open(t_game *game, t_entity *source, char **lines)
{
	if (!game || !lines)
		return (0);
	reset_dialog(game);
	game->dialog.active = 1;
	game->dialog.lines = lines;
	game->dialog.line_idx = 0;
	game->dialog.char_idx = 0;
	game->dialog.last_tick = 0;
	game->dialog.source = source;
	return (1);
}

static int	dialog_start(t_game *game, t_entity *target)
{
	char	**lines;

	if (target && target->name && game->badge_collected
		&& !game->player_costume_on
		&& ft_strncmp(target->name, "pnj_sec13", 10) == 0)
		return (start_nox_badge_dialog(game, target));
	if (target && target->name && game->badge_collected
		&& game->player_costume_on && is_in(target->name, "pnj_sec")
		&& ft_strncmp(target->name, "pnj_sec13", 10) != 0)
		return (start_guard_colleague_dialog(game, target));
	lines = load_dialog_lines(game, target->name, target->dialog_visits);
	if (!lines)
		return (0);
	if (!dialog_open(game, target, lines))
	{
		free_split_array(lines);
		return (0);
	}
	if (!dialog_should_redirect(game, target->name))
		target->dialog_visits++;
	return (1);
}

int	update_dialog(t_game *game, t_entity *player)
{
	t_entity	*target;

	if (!game || !player)
		return (0);
	if (game->show_game_over || game->pending_respawn)
		return (reset_dialog(game), 0);
	if (game->dialog.active)
		return (dialog_handle_active(game));
	if (try_auto_dialog(game, player))
		return (1);
	target = find_dialog_target(game, player);
	if (!game->keys[KEY_ENTER_IDX] || !target
		|| !dialog_start(game, target))
		return (0);
	game->keys[KEY_ENTER_IDX] = 0;
	return (1);
}

void	reset_dialog(t_game *game)
{
	if (!game)
		return ;
	if (game->dialog.lines)
		free_split_array(game->dialog.lines);
	ft_bzero(&game->dialog, sizeof(t_dialog));
	game->dressing_pending = 0;
	if (game->nox_badge_fail)
	{
		game->nox_badge_fail = 0;
		schedule_respawn(game);
	}
}

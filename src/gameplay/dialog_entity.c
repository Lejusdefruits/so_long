/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_entity.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	choice_has_response(const char *line)
{
	t_dialog_choice	choice;

	if (!dialog_choice_parse(line, &choice))
		return (0);
	return (choice.left_resp[0] || choice.right_resp[0]);
}

static int	dialog_has_npc_after(t_dialog *d)
{
	int			i;
	int			is_player;
	char		*line;

	if (!d || !d->lines)
		return (0);
	line = d->lines[d->line_idx];
	if (line && choice_has_response(line))
		return (1);
	i = d->line_idx + 1;
	while (d->lines[i])
	{
		if (choice_has_response(d->lines[i]))
			return (1);
		dialog_line_text(d->lines[i], &is_player);
		if (!is_player)
			return (1);
		i++;
	}
	return (0);
}

static void	face_entity_to_player(t_entity *e, t_entity *player)
{
	int	diff[2];

	diff[0] = player->pos.x - e->pos.x;
	diff[1] = player->pos.y - e->pos.y;
	if (abs(diff[0]) >= abs(diff[1]) && diff[0] >= 0)
		e->facing_dir = IDLE_RIGHT;
	else if (abs(diff[0]) >= abs(diff[1]))
		e->facing_dir = IDLE_LEFT;
	else if (diff[1] >= 0)
		e->facing_dir = IDLE_DOWN;
	else
		e->facing_dir = IDLE_UP;
}

int	dialog_lock_entity(t_game *game, t_entity *e)
{
	t_dialog	*d;

	if (!game || !e)
		return (0);
	d = &game->dialog;
	if (!d->active || d->source != e || !dialog_has_npc_after(d))
		return (0);
	if (!game->player)
		return (1);
	face_entity_to_player(e, game->player);
	return (1);
}

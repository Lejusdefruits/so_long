/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_choice_apply.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 08:40:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/13 08:40:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	dialog_update_dressing(t_game *game, const char *option);
void	dialog_update_nox_badge_refusal(t_game *game, const char *option);
void	apply_choice_response(t_dialog *d, char *resp_line);

static char	*build_response_line(const char *response)
{
	const char	*trimmed;

	if (!response || !response[0])
		return (NULL);
	trimmed = dialog_line_strip_name(response, NULL);
	if ((trimmed && trimmed != response)
		|| dialog_choice_prefix_len(response)
		|| ft_strncmp(response, "pnj:", 4) == 0
		|| ft_strncmp(response, "npc:", 4) == 0
		|| ft_strncmp(response, "n:", 2) == 0
		|| ft_strncmp(response, "p:", 2) == 0
		|| ft_strncmp(response, "player:", 7) == 0)
		return (ft_strdup(response));
	return (ft_strjoin("pnj:", response));
}

static void	apply_choice_simple(t_dialog *d, char *new_line)
{
	if (!d || !new_line)
		return ;
	if (d->lines && d->lines[d->line_idx])
		free(d->lines[d->line_idx]);
	if (d->lines)
		d->lines[d->line_idx] = new_line;
	else
		free(new_line);
	d->char_idx = 0;
	d->last_tick = 0;
	d->choice_idx = 0;
}

void	dialog_apply_choice(t_game *game, const char *option,
		const char *response)
{
	t_dialog	*d;
	char		*new_line;
	char		*resp_line;

	if (!game || !option)
		return ;
	d = &game->dialog;
	new_line = ft_strjoin("p:", option);
	if (!new_line)
		return ;
	resp_line = build_response_line(response);
	dialog_update_badge_rumor(game, response);
	dialog_update_dressing(game, option);
	dialog_update_nox_badge_refusal(game, option);
	apply_choice_simple(d, new_line);
	apply_choice_response(d, resp_line);
}

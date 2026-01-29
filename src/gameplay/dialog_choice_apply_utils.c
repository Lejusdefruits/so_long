/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_choice_apply_utils.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	count_lines(char **lines)
{
	int	count;

	count = 0;
	while (lines && lines[count])
		count++;
	return (count);
}

static char	**insert_choice_response(t_dialog *d, char *resp_line)
{
	char	**new_lines;
	int		count;

	count = count_lines(d->lines);
	new_lines = ft_calloc(sizeof(char *) * (count + 2), 1);
	if (!new_lines)
		return (NULL);
	ft_memcpy(new_lines, d->lines, sizeof(char *) * (d->line_idx + 1));
	new_lines[d->line_idx + 1] = resp_line;
	if (count > d->line_idx + 1)
		ft_memcpy(&new_lines[d->line_idx + 2],
			&d->lines[d->line_idx + 1],
			sizeof(char *) * (count - d->line_idx - 1));
	free(d->lines);
	return (new_lines);
}

void	apply_choice_response(t_dialog *d, char *resp_line)
{
	int	is_player;

	if (!resp_line || !d->lines)
		return (free(resp_line));
	if (d->lines[d->line_idx + 1]
		&& dialog_line_text(d->lines[d->line_idx + 1], &is_player)
		&& !is_player)
		return (free(d->lines[d->line_idx + 1]),
			d->lines[d->line_idx + 1] = resp_line, (void)0);
	d->lines = insert_choice_response(d, resp_line);
	if (!d->lines)
		return (free(resp_line));
}

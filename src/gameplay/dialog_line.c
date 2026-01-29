/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_line.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	starts_with(const char *line, const char *prefix)
{
	size_t	len;

	if (!line || !prefix)
		return (0);
	len = ft_strlen(prefix);
	return (ft_strncmp(line, prefix, len) == 0);
}

int	dialog_choice_prefix_len(const char *line)
{
	if (!line)
		return (0);
	if (starts_with(line, "choice:"))
		return (7);
	if (starts_with(line, "c:"))
		return (2);
	return (0);
}

static const char	*player_prefix_text(const char *line, int *is_player)
{
	if (starts_with(line, "p:"))
	{
		if (is_player)
			*is_player = 1;
		return (line + 2);
	}
	if (starts_with(line, "player:"))
	{
		if (is_player)
			*is_player = 1;
		return (line + 7);
	}
	return (NULL);
}

const char	*dialog_line_text(const char *line, int *is_player)
{
	int	prefix;

	if (is_player)
		*is_player = 0;
	line = dialog_line_strip_name(line, NULL);
	if (!line)
		return (NULL);
	prefix = dialog_choice_prefix_len(line);
	if (prefix)
	{
		if (is_player)
			*is_player = 1;
		return (line + prefix);
	}
	if (player_prefix_text(line, is_player))
		return (player_prefix_text(line, is_player));
	if (starts_with(line, "pnj:") || starts_with(line, "npc:"))
		return (line + 4);
	if (starts_with(line, "n:"))
		return (line + 2);
	return (line);
}

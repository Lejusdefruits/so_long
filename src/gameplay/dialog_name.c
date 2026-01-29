/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_name.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 11:20:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/13 11:20:00 by juu              ###   ########.fr       */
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

static int	is_known_prefix(const char *line)
{
	if (!line)
		return (0);
	if (starts_with(line, "pnj:") || starts_with(line, "npc:")
		|| starts_with(line, "n:") || starts_with(line, "p:")
		|| starts_with(line, "player:"))
		return (1);
	if (dialog_choice_prefix_len(line))
		return (1);
	return (0);
}

static void	copy_trimmed_name(const char *start, const char *end, char *name)
{
	size_t	len;

	if (!name || !start || !end || end <= start)
		return ;
	while (*start == ' ')
		start++;
	while (end > start && end[-1] == ' ')
		end--;
	if (end <= start)
		return ;
	len = end - start;
	if (len >= DIALOG_TEXT_MAX)
		len = DIALOG_TEXT_MAX - 1;
	ft_strlcpy(name, start, len + 1);
}

const char	*dialog_line_strip_name(const char *line, char *name)
{
	const char	*sep;

	if (name)
		name[0] = '\0';
	if (!line)
		return (NULL);
	sep = ft_strchr(line, '>');
	if (!sep || sep == line || !is_known_prefix(sep + 1))
		return (line);
	if (name)
		copy_trimmed_name(line, sep, name);
	return (sep + 1);
}

int	dialog_line_name(const char *line, char *name)
{
	const char	*next;

	if (!name)
		return (0);
	next = dialog_line_strip_name(line, name);
	if (!next || next == line || !name[0])
	{
		name[0] = '\0';
		return (0);
	}
	return (1);
}

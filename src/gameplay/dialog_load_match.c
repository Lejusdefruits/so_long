/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_load_match.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	name_match(const char *name, const char *token)
{
	size_t	len;

	if (!name || !token)
		return (0);
	len = ft_strlen(name);
	if (len != ft_strlen(token))
		return (0);
	return (ft_strncmp(name, token, len) == 0);
}

static int	name_match_len(const char *name, const char *token, size_t len)
{
	if (!name || !token)
		return (0);
	if (ft_strlen(name) != len)
		return (0);
	return (ft_strncmp(name, token, len) == 0);
}

static int	tag_condition_match(t_game *game, const char *tag)
{
	size_t	len;

	if (!tag || !tag[0])
		return (0);
	len = ft_strlen(tag);
	if (ft_strncmp(tag, "badge", 6) == 0 && len == 5)
		return (game && game->badge_collected);
	if (ft_strncmp(tag, "nobadge", 8) == 0 && len == 7)
		return (!game || !game->badge_collected);
	return (0);
}

int	dialog_token_match(t_game *game, const char *name,
		const char *token, int *tagged)
{
	const char	*sep;

	if (tagged)
		*tagged = 0;
	if (!token)
		return (0);
	sep = ft_strchr(token, '#');
	if (!sep)
		return (name_match(name, token));
	if (tagged)
		*tagged = 1;
	if (!name_match_len(name, token, (size_t)(sep - token)))
		return (0);
	return (tag_condition_match(game, sep + 1));
}

int	has_tagged_match(char **file, const char *name, t_game *game)
{
	char	**parts;
	int		i;
	int		tagged;

	i = 0;
	while (file && file[i])
	{
		parts = ft_split(file[i], '|');
		if (parts && dialog_token_match(game, name, parts[0], &tagged)
			&& tagged)
			return (free_split_array(parts), 1);
		free_split_array(parts);
		i++;
	}
	return (0);
}

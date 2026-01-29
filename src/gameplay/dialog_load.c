/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_load.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	dialog_token_match(t_game *game, const char *name,
		const char *token, int *tagged);
int	has_tagged_match(char **file, const char *name, t_game *game);

static char	**dup_dialog_lines(char **parts)
{
	char	**lines;
	int		total;
	int		i;

	total = 0;
	while (parts && parts[total])
		total++;
	if (total <= 1)
		return (NULL);
	lines = ft_calloc(sizeof(char *) * total, 1);
	if (!lines)
		return (NULL);
	i = 1;
	while (i < total)
	{
		lines[i - 1] = ft_strdup(parts[i]);
		if (!lines[i - 1])
			return (free_split_array(lines), NULL);
		i++;
	}
	return (lines);
}

static int	update_match_lines(char ***lines, char **parts,
		int *match_idx, int visit)
{
	char	**next;

	if (*match_idx == visit)
	{
		free_split_array(*lines);
		*lines = dup_dialog_lines(parts);
		return (1);
	}
	next = dup_dialog_lines(parts);
	if (next)
	{
		free_split_array(*lines);
		*lines = next;
	}
	(*match_idx)++;
	return (0);
}

static char	**find_dialog_lines(char **file, const char *name, int visit,
		t_game *game)
{
	t_dialog_find	st;
	char			**parts;
	char			**lines;

	lines = NULL;
	st.i = 0;
	st.match_idx = 0;
	st.prefer_tagged = has_tagged_match(file, name, game);
	if (visit < 0)
		visit = 0;
	while (file && file[st.i])
	{
		parts = ft_split(file[st.i], '|');
		if (parts && dialog_token_match(game, name, parts[0], &st.tagged)
			&& (!st.prefer_tagged || st.tagged))
		{
			if (update_match_lines(&lines, parts, &st.match_idx, visit))
				return (free_split_array(parts), lines);
		}
		free_split_array(parts);
		st.i++;
	}
	return (lines);
}

char	**load_dialog_lines(t_game *game, const char *name, int visit)
{
	char	**file;
	char	**lines;
	char	**redirect;
	char	*path;
	int		i;

	if (!game || !game->map || !name)
		return (NULL);
	path = ft_strjoin(game->map->map_path, "/ber/dialog.txt");
	if (!path)
		return (NULL);
	i = 0;
	if (!read_file(path, &file, &i, NULL))
		return (free(path), NULL);
	free(path);
	lines = find_dialog_lines(file, name, visit, game);
	if (lines && dialog_should_redirect(game, name))
	{
		redirect = dialog_build_redirect(lines);
		free_split_array(lines);
		lines = redirect;
	}
	free_split_array(file);
	return (lines);
}

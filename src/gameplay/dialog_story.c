/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_story.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 12:40:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/13 12:40:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const char	*redirect_line(int idx)
{
	if (idx == 1)
		return ("Aucune idee. Va aux infos du musee.");
	if (idx == 2)
		return ("Pas mon truc. Demande a l accueil.");
	if (idx == 3)
		return ("Je ne sais rien. Le stand d infos pourra t aider.");
	if (idx == 4)
		return ("Je sais pas trop. Les infos sont sur la place.");
	return ("Je sais pas. Demande au guichet info.");
}

int	dialog_should_redirect(t_game *game, const char *name)
{
	size_t	len;

	if (!game || !name || game->badge_rumor_heard)
		return (0);
	if (game->badge_collected)
		return (0);
	if (!is_in(name, "pnj") || is_in(name, "sec"))
		return (0);
	len = ft_strlen(INTEL_NPC_NAME);
	if (ft_strncmp(name, INTEL_NPC_NAME, len + 1) == 0)
		return (0);
	return (1);
}

static char	*build_redirect_line(const char *name)
{
	int		idx;
	int		i;
	char	*prefix;
	char	*line;

	idx = 0;
	if (name && name[0])
	{
		i = 0;
		while (name[i])
			idx += name[i++];
		idx %= 5;
		prefix = ft_strjoin(name, ">pnj:");
	}
	else
		prefix = ft_strdup("pnj:");
	if (!prefix)
		return (NULL);
	line = ft_strjoin(prefix, redirect_line(idx));
	free(prefix);
	return (line);
}

char	**dialog_build_redirect(char **lines)
{
	char	name[DIALOG_TEXT_MAX];
	char	**out;

	name[0] = '\0';
	if (lines && lines[0])
		dialog_line_name(lines[0], name);
	out = ft_calloc(sizeof(char *) * 3, 1);
	if (!out)
		return (NULL);
	out[0] = ft_strdup("p:Des infos sur le musee ?");
	out[1] = build_redirect_line(name);
	if (!out[0] || !out[1])
		return (free_split_array(out), NULL);
	return (out);
}

void	dialog_update_badge_rumor(t_game *game, const char *response)
{
	const char	*text;
	size_t		len;

	if (!game || game->badge_rumor_heard || !game->dialog.source
		|| !game->dialog.source->name)
		return ;
	len = ft_strlen(INTEL_NPC_NAME);
	if (ft_strncmp(game->dialog.source->name, INTEL_NPC_NAME, len + 1) != 0)
		return ;
	text = dialog_line_text(response, NULL);
	if (text && is_in(text, "badge"))
		game->badge_rumor_heard = 1;
}

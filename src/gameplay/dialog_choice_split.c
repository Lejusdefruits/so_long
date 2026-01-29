/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_choice_split.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	copy_trimmed(char *dst, const char *start, const char *end)
{
	size_t	len;

	if (!start || !end)
		return (0);
	while (start < end && *start == ' ')
		start++;
	while (end > start && end[-1] == ' ')
		end--;
	if (end <= start)
	{
		if (dst)
			dst[0] = '\0';
		return (0);
	}
	if (!dst)
		return (1);
	len = end - start;
	if (len >= DIALOG_TEXT_MAX)
		len = DIALOG_TEXT_MAX - 1;
	ft_strlcpy(dst, start, len + 1);
	return (1);
}

static int	split_option(const char *start, const char *end,
		char *opt, char *resp)
{
	const char	*sep;

	if (!start || !end)
		return (0);
	sep = ft_strchr(start, '>');
	if (sep && sep < end)
	{
		if (!copy_trimmed(opt, start, sep))
			return (0);
		if (resp)
			copy_trimmed(resp, sep + 1, end);
		return (1);
	}
	if (resp)
		resp[0] = '\0';
	return (copy_trimmed(opt, start, end));
}

static const char	*skip_spaces(const char *str)
{
	while (str && *str == ' ')
		str++;
	return (str);
}

int	dialog_choice_parse(const char *line, t_dialog_choice *choice)
{
	const char	*start;
	const char	*sep;
	int			prefix;

	if (!line || !choice)
		return (0);
	prefix = dialog_choice_prefix_len(line);
	if (!prefix)
		return (0);
	start = skip_spaces(line + prefix);
	sep = ft_strchr(start, ';');
	if (!sep || sep == start || !sep[1])
		return (0);
	if (!split_option(start, sep, choice->left, choice->left_resp))
		return (0);
	start = skip_spaces(sep + 1);
	return (split_option(start, start + ft_strlen(start),
			choice->right, choice->right_resp));
}

int	dialog_choice_split(const char *line, char *left, char *right)
{
	t_dialog_choice	choice;

	if (!dialog_choice_parse(line, &choice))
		return (0);
	if (left)
		ft_strlcpy(left, choice.left, DIALOG_TEXT_MAX);
	if (right)
		ft_strlcpy(right, choice.right, DIALOG_TEXT_MAX);
	return (1);
}

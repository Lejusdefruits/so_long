/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_choice_render.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	draw_choice_text(t_game *game, t_point pos, char *text, int color)
{
	mlx_string_put(game->mlx, game->win, pos.x, pos.y + 1, 0x000000, text);
	mlx_string_put(game->mlx, game->win, pos.x, pos.y, color, text);
}

static void	build_choice_line(char *dst, const char *src, int selected)
{
	if (!dst)
		return ;
	if (!src)
	{
		dst[0] = '\0';
		return ;
	}
	if (selected)
	{
		dst[0] = '>';
		dst[1] = ' ';
		ft_strlcpy(dst + 2, src, DIALOG_TEXT_MAX);
		return ;
	}
	dst[0] = ' ';
	dst[1] = ' ';
	ft_strlcpy(dst + 2, src, DIALOG_TEXT_MAX);
}

static void	draw_choice_option(t_game *game, t_point pos, char *text,
		int selected)
{
	char	buffer[DIALOG_TEXT_MAX + 3];
	int		color;

	if (selected)
		color = 0xFFFFFF;
	else
		color = 0x909090;
	build_choice_line(buffer, text, selected);
	draw_choice_text(game, pos, buffer, color);
}

void	render_dialog_choice(t_game *game, char *line)
{
	t_entity	*src;
	t_img		*box;
	t_point		pos;
	char		left[DIALOG_TEXT_MAX];
	char		right[DIALOG_TEXT_MAX];

	if (!game || !line)
		return ;
	if (!dialog_choice_split(line, left, right))
		return ;
	if (!dialog_prepare_box(game, 1, &src, &box))
		return ;
	pos = dialog_box_pos(game, src, box, 1);
	dialog_offset_text_pos(&pos, 1);
	draw_choice_option(game, pos, left, game->dialog.choice_idx == 0);
	pos.y += DIALOG_CHOICE_GAP;
	draw_choice_option(game, pos, right, game->dialog.choice_idx == 1);
}

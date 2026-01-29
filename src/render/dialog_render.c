/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	draw_dialog_text(t_game *game, t_point pos, char *buffer)
{
	mlx_string_put(game->mlx, game->win, pos.x, pos.y + 1, 0x000000, buffer);
	mlx_string_put(game->mlx, game->win, pos.x, pos.y, 0xFFFFFF, buffer);
}

static void	dialog_fill_text(t_dialog *d, const char *text, char *buffer)
{
	int	len;

	len = ft_strlen(text);
	if (d->char_idx < len)
		len = d->char_idx;
	if (len >= DIALOG_TEXT_MAX)
		len = DIALOG_TEXT_MAX - 1;
	ft_strlcpy(buffer, text, len + 1);
}

static void	render_dialog_line(t_game *game, char *line)
{
	t_entity	*src;
	t_img		*box;
	t_point		pos;
	int			is_player;
	char		buffer[DIALOG_TEXT_MAX];

	if (!dialog_line_text(line, &is_player))
		return ;
	if (!dialog_prepare_box(game, is_player, &src, &box))
		return ;
	pos = dialog_box_pos(game, src, box, is_player);
	dialog_offset_text_pos(&pos, is_player);
	if (!is_player && dialog_line_name(line, buffer))
	{
		pos.y -= DIALOG_NAME_OFFSET_Y;
		draw_dialog_text(game, pos, buffer);
		pos.y += DIALOG_NAME_OFFSET_Y;
	}
	dialog_fill_text(&game->dialog, dialog_line_text(line, NULL), buffer);
	draw_dialog_text(game, pos, buffer);
}

void	draw_dialog_box(t_game *game)
{
	t_point		pos;
	t_entity	*src;
	t_img		*box;
	char		*line;
	int			is_player;

	if (!game || game->show_game_over || !game->dialog.active
		|| !game->dialog.lines)
		return ;
	line = game->dialog.lines[game->dialog.line_idx];
	if (!line)
		return ;
	is_player = 0;
	if (!dialog_choice_split(line, NULL, NULL))
		dialog_line_text(line, &is_player);
	else
		is_player = 1;
	if (!dialog_prepare_box(game, is_player, &src, &box))
		return ;
	pos = dialog_box_pos(game, src, box, is_player);
	pos.x += DIALOG_BOX_OFFSET_X;
	put_img_to_img_transparent(&game->canvas, box, pos, 0x000000);
}

void	render_dialog(t_game *game)
{
	char	*line;

	if (!game || game->show_game_over || !game->dialog.active
		|| !game->dialog.lines)
		return ;
	line = game->dialog.lines[game->dialog.line_idx];
	if (dialog_choice_split(line, NULL, NULL))
	{
		render_dialog_choice(game, line);
		return ;
	}
	if (!line)
		return ;
	render_dialog_line(game, line);
}

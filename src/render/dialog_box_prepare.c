/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dialog_box_prepare.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*g_dialog_box_names[DIALOG_BOX_COUNT] = {
	"dialog_1",
	"dialog_2",
	"dialog_3",
	"dialog_4",
	"dialog_5",
	"dialog_6"
};

static int	ensure_dialog_box(t_game *game, t_img *box, char *name)
{
	char	*path;

	if (box->img)
		return (1);
	path = get_xpm_path(SPRITES_DIR, name);
	if (!path)
		return (0);
	if (!load_xpm_to_img(game->mlx, path, box))
		return (free(path), 0);
	free(path);
	return (1);
}

static int	dialog_box_index(const char *line)
{
	const char	*text;
	int			idx;
	int			max_chars;
	int			len;

	text = dialog_line_text(line, NULL);
	len = 0;
	if (text)
		len = ft_strlen(text);
	idx = 0;
	while (idx < DIALOG_BOX_COUNT - 1)
	{
		max_chars = (144 + (48 * idx) - (DIALOG_TEXT_OFFSET_X * 2))
			/ DIALOG_CHAR_WIDTH;
		if (len <= max_chars)
			break ;
		idx++;
	}
	return (idx);
}

t_point	dialog_box_pos(t_game *game, t_entity *src, t_img *box, int below)
{
	t_point	pos;
	int		w;
	int		h;

	w = box->width;
	h = box->height;
	pos.x = src->pos.x + game->screen_x + (FRAME_WIDTH / 2) - (w / 2);
	if (below)
		pos.y = src->pos.y + game->screen_y
			+ entity_frame_height(src) + PLAYER_DIALOG_BOX_OFFSET_Y;
	else
		pos.y = src->pos.y + game->screen_y - h + NPC_DIALOG_BOX_OFFSET_Y;
	if (pos.x < 0)
		pos.x = 0;
	if (pos.y < 0)
		pos.y = 0;
	if (pos.x > game->win_width - w)
		pos.x = game->win_width - w;
	if (pos.y > game->win_height - h)
		pos.y = game->win_height - h;
	return (pos);
}

int	dialog_prepare_box(t_game *game, int is_player,
		t_entity **src, t_img **box)
{
	char		*name;
	int			idx;

	if (!game || !src || !box || (!is_player && !game->dialog.lines))
		return (0);
	if (is_player)
	{
		*src = game->player;
		*box = &game->player_dialog_box;
		return (*src && ensure_dialog_box(game, *box, "p_dialog"));
	}
	*src = game->dialog.source;
	idx = dialog_box_index(game->dialog.lines[game->dialog.line_idx]);
	name = g_dialog_box_names[idx];
	*box = &game->dialog_boxes[idx];
	return (*src && ensure_dialog_box(game, *box, name));
}

void	dialog_offset_text_pos(t_point *pos, int is_player)
{
	if (!pos)
		return ;
	if (is_player)
	{
		pos->x += PLAYER_DIALOG_TEXT_OFFSET_X;
		pos->y += PLAYER_DIALOG_TEXT_OFFSET_Y;
	}
	else
	{
		pos->x += DIALOG_TEXT_OFFSET_X;
		pos->y += DIALOG_TEXT_OFFSET_Y;
	}
}

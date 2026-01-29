/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lamp_glow_render.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:20:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/13 06:39:32 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const t_lamp_glow	g_lamp_glows[] = {
{{20, 19}, 5, 0},
{{11, 23}, 5, 0},
{{1, 13}, 2, 0},
{{1, 6}, 5, 0},
{{35, 23}, 2, 1},
{{7, 11}, 2, 1},
{{7, 2}, 2, 1}
};

static int	load_lamp_glow(t_game *game, t_img *img, char *name)
{
	char	*path;

	if (img->img)
		return (1);
	path = get_xpm_path(SPRITES_DIR, name);
	if (!path)
		return (0);
	if (!load_xpm_to_img(game->mlx, path, img))
		return (free(path), 0);
	free(path);
	return (1);
}

static int	ensure_lamp_glows(t_game *game)
{
	if (!game || !game->mlx)
		return (0);
	if (!load_lamp_glow(game, &game->lamp_glow_l, "lamp_glow_l"))
		return (0);
	if (!load_lamp_glow(game, &game->lamp_glow_r, "lamp_glow_r"))
		return (0);
	return (1);
}

static void	render_lamp_glow(t_game *game, t_img *glow, t_point tile)
{
	t_point	pos;

	if (!game || !glow || !glow->img)
		return ;
	pos.x = (tile.x * FRAME_WIDTH) + (FRAME_WIDTH / 2);
	pos.x -= glow->width / 2;
	pos.x += game->screen_x;
	pos.y = (tile.y * FRAME_WIDTH) + (FRAME_WIDTH / 2);
	pos.y -= glow->height / 2;
	pos.y += game->screen_y;
	put_img_to_img_alpha(&game->canvas, glow, pos, LAMP_GLOW_ALPHA);
}

static int	should_render_lamp_glows(t_game *game)
{
	if (!game || !game->map || !game->map->map_path)
		return (0);
	if (!is_in(game->map->map_path, "main"))
		return (0);
	if (game->day_night_factor > NIGHT_BRIGHTNESS)
		return (0);
	return (1);
}

void	render_lamp_glows(t_game *game, int layer)
{
	t_img	*img;
	int		i;
	int		count;

	if (!should_render_lamp_glows(game))
		return ;
	if (!ensure_lamp_glows(game))
		return ;
	count = (int)(sizeof(g_lamp_glows) / sizeof(g_lamp_glows[0]));
	i = 0;
	while (i < count)
	{
		if (g_lamp_glows[i].layer == layer)
		{
			img = &game->lamp_glow_l;
			if (g_lamp_glows[i].is_right)
				img = &game->lamp_glow_r;
			render_lamp_glow(game, img, g_lamp_glows[i].tile);
		}
		i++;
	}
}

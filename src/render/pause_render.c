/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pause_render.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 15:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	ensure_blur(t_game *game)
{
	if (game->blur.img)
		return (1);
	if (!create_new_img(game, game->win_width, game->win_height,
			&game->blur))
		return (0);
	return (1);
}

static int	ensure_pause_overlay(t_game *game)
{
	char	*path;

	if (game->pause_overlay.img)
		return (1);
	path = get_xpm_path(SPRITES_DIR, "pause");
	if (!path)
		return (0);
	if (!load_xpm_to_img(game->mlx, path, &game->pause_overlay))
		return (free(path), 0);
	free(path);
	return (1);
}

static void	render_pause_overlay(t_game *game, t_img *dst)
{
	t_point	pos;

	if (!game || !dst || !game->pause_overlay.img)
		return ;
	pos = point_new((game->win_width - game->pause_overlay.width) / 2,
			(game->win_height - game->pause_overlay.height) / 3);
	put_img_to_img_transparent(dst, &game->pause_overlay, pos, 0x000000);
}

static int	pause_blur_ready(t_game *game)
{
	if (game->pause_ready)
		return (1);
	if (!blur_img_downscale(&game->canvas, &game->blur, GAME_OVER_BLUR_SCALE))
		return (0);
	render_pause_overlay(game, &game->blur);
	game->pause_ready = 1;
	return (1);
}

void	render_pause_frame(t_game *game)
{
	if (!game)
		return ;
	if (!ensure_pause_overlay(game)
		|| !ensure_blur(game)
		|| !pause_blur_ready(game))
	{
		render_pause_overlay(game, &game->canvas);
		mlx_put_image_to_window(game->mlx, game->win, game->canvas.img, 0, 0);
		return ;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->blur.img, 0, 0);
}

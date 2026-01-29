/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_over_render.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 10:12:00 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/10 10:12:00 by jubrouss         ###   ########.fr       */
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

static void	display_canvas_with_overlay(t_game *game)
{
	render_game_over_overlay(game, &game->canvas);
	mlx_put_image_to_window(game->mlx, game->win, game->canvas.img, 0, 0);
}

void	render_game_over_frame(t_game *game)
{
	if (!game)
		return ;
	if (!ensure_blur(game))
	{
		display_canvas_with_overlay(game);
		return ;
	}
	if (!game->blur_ready)
	{
		if (!blur_img_downscale(&game->canvas, &game->blur,
				GAME_OVER_BLUR_SCALE))
		{
			display_canvas_with_overlay(game);
			return ;
		}
		render_game_over_overlay(game, &game->blur);
		game->blur_ready = 1;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->blur.img, 0, 0);
}

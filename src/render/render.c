/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 00:08:15 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/13 06:20:12 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	put_info_line(t_game *game, int y, const char *text, int color)
{
	if (!game || !text || !game->mlx || !game->win)
		return ;
	mlx_string_put(game->mlx, game->win, 1600, y + 1, 0x000000,
		(char *)text);
	mlx_string_put(game->mlx, game->win, 1600, y, color, (char *)text);
}

void	display_game_info(t_game *game, t_entity *player)
{
	char	buffer[128];
	int		y;

	y = 24;
	snprintf(buffer, sizeof(buffer), "Map: %s", game->map->map_path);
	put_info_line(game, y, buffer, 0x00E0FF);
	y += 18;
	snprintf(buffer, sizeof(buffer), "Pos px: %d, %d", player->pos.x,
		player->pos.y);
	put_info_line(game, y, buffer, 0xFFFFFF);
	y += 18;
	snprintf(buffer, sizeof(buffer), "Tile: %d, %d",
		player->pos.x / FRAME_WIDTH, player->pos.y / FRAME_WIDTH);
	put_info_line(game, y, buffer, 0xFFFFFF);
	y += 18;
	snprintf(buffer, sizeof(buffer), "Layer: %d / %d (up: %d)",
		player->layer, game->map->nb_layers - 1, player->up_layer);
	put_info_line(game, y, buffer, 0xFFFFFF);
}

static int	ensure_canvas(t_game *game)
{
	static int	created = 0;

	if (created)
		return (1);
	if (!create_new_img(game, game->win_width, game->win_height,
			&game->canvas))
		return (0);
	created = 1;
	return (1);
}

static void	render_layer(t_game *game, t_entity *player, int i, int f_idx)
{
	int	cam_x;
	int	cam_y;
	int	player_x;
	int	player_y;

	cam_x = game->screen_x;
	cam_y = game->screen_y;
	put_img_to_img_transparent(&game->canvas, &game->layers[i],
		point_new(cam_x, cam_y), 0x000000);
	render_lamp_glows(game, i);
	if (i == player->layer)
	{
		render_entities(game, cam_x, cam_y);
		player_x = (game->win_width / 2) - (FRAME_WIDTH / 2);
		player_y = (game->win_height / 2) - (FRAME_HEIGHT / 2);
		if (player->frames && player->frames[f_idx].img)
			put_img_to_img_transparent(&game->canvas, &player->frames[f_idx],
				point_new(player_x, player_y), 0x000000);
	}
}

int	render(t_game *game, t_entity *player)
{
	int	i;
	int	f_idx;

	if (!ensure_canvas(game))
		return (0);
	fill_img_color(&game->canvas, 0x000000);
	f_idx = player->facing_dir + player->current_frame;
	if (f_idx < 0 || f_idx >= player->total_frames)
		f_idx = 0;
	update_camera(game, player);
	i = 0;
	while (i < game->map->nb_layers)
		render_layer(game, player, i++, f_idx);
	apply_day_night_filter(game, &game->canvas);
	draw_dialog_box(game);
	if (game->show_game_over)
		render_game_over_frame(game);
	else if (game->is_paused)
		render_pause_frame(game);
	else
		mlx_put_image_to_window(game->mlx, game->win, game->canvas.img, 0, 0);
	display_game_info(game, player);
	render_dialog(game);
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_mem.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 07:16:33 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 04:38:27 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_split_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

static void	destroy_game_images(t_game *game, t_entity *player)
{
	int	i;

	if (player && player->frames)
		free_frames(game, player->frames, FRAME_COUNT);
	if (player && player->spritesheet.img)
		mlx_destroy_image(game->mlx, player->spritesheet.img);
	if (game->canvas.img)
		mlx_destroy_image(game->mlx, game->canvas.img);
	if (game->blur.img)
		mlx_destroy_image(game->mlx, game->blur.img);
	i = 0;
	while (i < DIALOG_BOX_COUNT)
	{
		if (game->dialog_boxes[i].img)
			mlx_destroy_image(game->mlx, game->dialog_boxes[i].img);
		i++;
	}
	if (game->player_dialog_box.img)
		mlx_destroy_image(game->mlx, game->player_dialog_box.img);
	if (game->lamp_glow_l.img)
		mlx_destroy_image(game->mlx, game->lamp_glow_l.img);
	if (game->lamp_glow_r.img)
		mlx_destroy_image(game->mlx, game->lamp_glow_r.img);
	if (game->pause_overlay.img)
		mlx_destroy_image(game->mlx, game->pause_overlay.img);
}

void	destroy_layers(t_game *game)
{
	int	i;

	if (!game->layers_loaded)
		return ;
	i = 0;
	while (i < 6)
	{
		if (game->layers[i].img)
			mlx_destroy_image(game->mlx, game->layers[i].img);
		i++;
	}
}

void	free_map(t_game *game, t_map *map)
{
	int	i;

	if (!map)
		return ;
	free_entities(game, map);
	if (map->map_grid)
	{
		i = 0;
		while (i < map->height && map->map_grid[i])
			free(map->map_grid[i++]);
		free(map->map_grid);
	}
	if (map->actions)
		free_split_array(map->actions);
	free(map->map_path);
	free(map);
}

void	cleanup_game(t_game *game, t_entity *player)
{
	if (!game)
		return ;
	destroy_game_images(game, player);
	destroy_game_over_overlay(game);
	destroy_layers(game);
	reset_dialog(game);
	free_map(game, game->map);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	gnl_clear();
}

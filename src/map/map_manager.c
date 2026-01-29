/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_manager.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 03:22:43 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/06 04:45:37 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	update_layer_map1(t_entity *player)
{
	t_rect	rect1;
	t_rect	rect2;

	rect1 = rect_new(28, 524, 290, 576);
	rect2 = rect_new(482, 738, player->speed, 250);
	if (point_in_rect(player->pos, rect2))
		player->up_layer *= -1;
	else if (point_in_rect(player->pos, rect1) && player->up_layer == 1)
		player->layer = 2;
	else
		player->layer = 4;
}

static int	load_new_map(t_game *game, char *map_name)
{
	t_map	*new_map;

	new_map = malloc(sizeof(t_map));
	if (!new_map)
		return (0);
	ft_bzero(new_map, sizeof(t_map));
	new_map->map_path = build_map_path(map_name);
	if (!new_map->map_path)
		return (free(new_map), 0);
	game->map = new_map;
	if (!init_map(game) || !get_map_data(game)
		|| !load_entities(game) || !load_layers(game))
	{
		free_map(game, new_map);
		return (0);
	}
	return (1);
}

static int	clamp_layer(t_game *game, int base_layer)
{
	if (base_layer >= game->map->nb_layers)
		return (game->map->nb_layers - 1);
	if (base_layer < 0)
		return (0);
	return (base_layer);
}

static void	reset_player_on_map(t_game *game, t_entity *player, int layer)
{
	player->pos = point_new(game->map->spawn_point.x * FRAME_WIDTH,
			game->map->spawn_point.y * FRAME_WIDTH
			- (FRAME_HEIGHT - FRAME_WIDTH));
	player->layer = layer;
	player->up_layer = 1;
}

int	change_map(t_game *game, t_entity *player, char *map_name, int base_layer)
{
	t_map	*old_map;

	if (!game || !player || !map_name)
		return (0);
	reset_dialog(game);
	old_map = game->map;
	destroy_layers(game);
	game->layers_loaded = 0;
	if (!load_new_map(game, map_name))
	{
		game->map = old_map;
		if (old_map && !game->layers_loaded)
			load_layers(game);
		return (0);
	}
	if (old_map)
		free_map(game, old_map);
	game->movement_locked = 0;
	game->chasing_guard = NULL;
	reset_player_on_map(game, player, clamp_layer(game, base_layer));
	return (1);
}

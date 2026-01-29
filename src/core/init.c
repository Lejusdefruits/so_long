/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 15:03:02 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 12:02:38 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	reset_game_images(t_game *game)
{
	int	i;

	ft_bzero(&game->blur, sizeof(t_img));
	i = 0;
	while (i < DIALOG_BOX_COUNT)
		ft_bzero(&game->dialog_boxes[i++], sizeof(t_img));
	ft_bzero(&game->player_dialog_box, sizeof(t_img));
	ft_bzero(&game->lamp_glow_l, sizeof(t_img));
	ft_bzero(&game->lamp_glow_r, sizeof(t_img));
	ft_bzero(&game->pause_overlay, sizeof(t_img));
}

static void	reset_game_state(t_game *game)
{
	ft_bzero(game->keys, sizeof(game->keys));
	game->layers_loaded = 0;
	game->player = NULL;
	game->is_paused = 0;
	game->score = 0;
	game->jokond_hidden = 0;
	game->badge_rumor_heard = 0;
	game->badge_collected = 0;
	game->pending_respawn = 0;
	game->door_swap_until = 0;
	game->door_swap_map = NULL;
	game->door_swap_from = NULL;
	game->door_swap_to = NULL;
	game->player_costume_on = 0;
	game->dressing_pending = 0;
	game->nox_badge_fail = 0;
	game->show_game_over = 0;
	game->game_over_entity = NULL;
	reset_game_images(game);
	game->blur_ready = 0;
	game->pause_ready = 0;
	game->day_night_factor = DAY_BRIGHTNESS;
	ft_bzero(&game->dialog, sizeof(t_dialog));
	game->movement_locked = 0;
	game->chasing_guard = NULL;
}

static int	init_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	mlx_get_screen_size(game->mlx, &game->win_width, &game->win_height);
	if (game->win_height > 0 && game->win_width > game->win_height * 2)
		game->win_width /= 2;
	game->win = mlx_new_window(game->mlx, game->win_width,
			game->win_height, "so_long");
	if (!game->win)
		return (0);
	return (1);
}

int	init_game(t_game *game, char *map_name)
{
	game->map = malloc(sizeof(t_map));
	if (!game->map)
		return (0);
	ft_bzero(game->map, sizeof(t_map));
	reset_game_state(game);
	if (!init_window(game))
		return (free(game->map), 0);
	game->map->map_path = build_map_path(map_name);
	if (!game->map->map_path)
		return (free(game->map), 0);
	return (1);
}

int	__init__(t_game *game, t_entity *player, char *map_name, int base_layer)
{
	if (!init_game(game, map_name))
		return (0);
	if (!init_map(game))
		return (0);
	if (!get_map_data(game))
		return (0);
	if (!parse_map(game))
		return (0);
	if (!init_all_entity(game, player, base_layer))
		return (0);
	return (1);
}

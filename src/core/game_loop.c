/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 23:28:53 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 04:52:47 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

static int	handle_map_change(t_game_data *data, char *curr_action)
{
	if (curr_action && !is_in(data->game->map->map_path, curr_action))
	{
		data->game->keys[KEY_ENTER_IDX] = 0;
		if (!change_map(data->game, data->player, curr_action, 0))
		{
			data->game->is_paused = 1;
			return (0);
		}
		data->game->is_paused = 0;
	}
	return (1);
}

static int	handle_pending_respawn(t_game *game)
{
	if (!game->pending_respawn)
		return (0);
	if (!game->keys[KEY_ENTER_IDX])
		return (1);
	game->keys[KEY_ENTER_IDX] = 0;
	perform_respawn(game);
	return (1);
}

static void	game_tick(t_game_data *data)
{
	char	*curr_action;
	long	now;

	now = now_ms();
	update_player_direction(data->player, data->game);
	animate_entities(data->game);
	update_lasers(data->game, now);
	update_guard_chase(data->game, now);
	if (update_dialog(data->game, data->player))
		return ;
	if (is_in(data->game->map->map_path, "main"))
		update_layer_map1(data->player);
	curr_action = actions(data->game, data->player, data->player->pos);
	if (is_in(curr_action, "exit"))
		mlx_loop_end(data->game->mlx);
	else if (!handle_map_change(data, curr_action))
	{
		if (curr_action)
			free(curr_action);
		return ;
	}
	if (curr_action)
		free(curr_action);
	move_player(data->player, data->game);
}

int	game_loop(void *param)
{
	t_game_data		*data;
	static long		last_render = 0;
	static long		last_tick = 0;
	long			current_time;

	data = (t_game_data *)param;
	current_time = now_ms();
	handle_pending_respawn(data->game);
	if (last_tick && current_time - last_tick < 16)
		return (usleep((16 - (current_time - last_tick)) * 1000), 0);
	last_tick = current_time;
	if (!data->game->is_paused)
		game_tick(data);
	if (current_time - last_render >= 16)
	{
		render(data->game, data->player);
		last_render = current_time;
	}
	return (0);
}

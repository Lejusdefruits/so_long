/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 09:51:39 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 09:39:21 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	set_key_state(t_game *game, int keycode, int state)
{
	if (keycode == KEY_W || keycode == KEY_UP)
		game->keys[KEY_UP_IDX] = state;
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		game->keys[KEY_DOWN_IDX] = state;
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		game->keys[KEY_LEFT_IDX] = state;
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		game->keys[KEY_RIGHT_IDX] = state;
	else if (keycode == KEY_ENTER)
		game->keys[KEY_ENTER_IDX] = state;
	else if (keycode == KEY_P)
		game->keys[KEY_P_IDX] = state;
}

static void	hide_jokond(t_game *game)
{
	if (!game)
		return ;
	game->jokond_hidden = 1;
	set_entity_visibility(game, "jokond", 0);
}

int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_P && !game->keys[KEY_P_IDX]
		&& !game->show_game_over && !game->pending_respawn)
	{
		game->is_paused = !game->is_paused;
		game->pause_ready = 0;
	}
	if (keycode == KEY_G && !game->show_game_over && !game->pending_respawn)
		schedule_respawn(game);
	if (keycode == KEY_HIDE_JOKOND)
		hide_jokond(game);
	set_key_state(game, keycode, 1);
	if (keycode == KEY_ESC)
		mlx_loop_end(game->mlx);
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	set_key_state(game, keycode, 0);
	return (0);
}

int	close_window(t_game *game)
{
	mlx_loop_end(game->mlx);
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:45:29 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/06 09:32:11 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	compute_move(t_game *game, int *move_x, int *move_y)
{
	*move_x = 0;
	*move_y = 0;
	if (game->keys[KEY_UP_IDX] && !game->keys[KEY_DOWN_IDX])
		*move_y = -1;
	if (game->keys[KEY_DOWN_IDX] && !game->keys[KEY_UP_IDX])
		*move_y = 1;
	if (game->keys[KEY_LEFT_IDX] && !game->keys[KEY_RIGHT_IDX])
		*move_x = -1;
	if (game->keys[KEY_RIGHT_IDX] && !game->keys[KEY_LEFT_IDX])
		*move_x = 1;
}

static void	apply_move(t_point *pos, t_point move, int spd)
{
	float	diagonal_factor;

	diagonal_factor = 0.607f;
	if (move.x != 0 && move.y != 0)
	{
		pos->x += (int)(move.x * spd * diagonal_factor);
		pos->y += (int)(move.y * spd * diagonal_factor);
	}
	else
	{
		pos->x += move.x * spd;
		pos->y += move.y * spd;
	}
}

void	get_new_pos(t_game *game, int *new_x, int *new_y, int speed)
{
	int		move_x;
	int		move_y;
	t_point	pos;
	t_point	move;

	compute_move(game, &move_x, &move_y);
	pos = point_new(*new_x, *new_y);
	move = point_new(move_x, move_y);
	apply_move(&pos, move, speed);
	*new_x = pos.x;
	*new_y = pos.y;
}

void	move_player(t_entity *player, t_game *game)
{
	int	new_x;
	int	new_y;

	if (game->movement_locked || game->dialog.active)
		return ;
	new_x = player->pos.x;
	new_y = player->pos.y;
	get_new_pos(game, &new_x, &new_y, player->speed);
	if (!collide(game, player, new_x, new_y))
	{
		player->pos.x = new_x;
		player->pos.y = new_y;
	}
}

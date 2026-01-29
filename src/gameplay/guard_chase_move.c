/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guard_chase_move.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:10:41 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/09 12:10:41 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const int	g_dx[4] = {1, 0, -1, 0};
static const int	g_dy[4] = {0, -1, 0, 1};

void	update_guard_facing(t_entity *guard, int step_x, int step_y);
int		guard_can_move(t_game *game, t_entity *guard, int nx, int ny);

static int	step_delta(int delta, int step)
{
	int	move;

	if (!delta)
		return (0);
	move = (delta > 0) - (delta < 0);
	move *= step;
	if (abs(delta) < step)
		move = delta;
	return (move);
}

static int	guard_move_dir(t_game *game, t_entity *guard, int dir, int step)
{
	int	nx;
	int	ny;

	nx = guard->pos.x + g_dx[dir] * step;
	ny = guard->pos.y + g_dy[dir] * step;
	if (!guard_can_move(game, guard, nx, ny))
		return (0);
	guard->pos.x = nx;
	guard->pos.y = ny;
	update_guard_facing(guard, g_dx[dir] * step, g_dy[dir] * step);
	return (1);
}

static int	guard_move_axis(t_game *game, t_entity *guard,
		t_point delta, int step)
{
	int	move_x;
	int	move_y;

	move_x = step_delta(delta.x, step);
	move_y = step_delta(delta.y, step);
	if (!guard_can_move(game, guard, guard->pos.x + move_x,
			guard->pos.y + move_y))
		return (0);
	guard->pos.x += move_x;
	guard->pos.y += move_y;
	update_guard_facing(guard, move_x, move_y);
	return (1);
}

static int	guard_move_direct(t_game *game, t_entity *guard,
		t_point target, int step)
{
	t_point	delta;

	delta.x = target.x - guard->pos.x;
	delta.y = target.y - guard->pos.y;
	if (abs(delta.x) >= abs(delta.y))
	{
		if (delta.x && guard_move_axis(game, guard,
				point_new(delta.x, 0), step))
			return (1);
		if (delta.y && guard_move_axis(game, guard,
				point_new(0, delta.y), step))
			return (1);
		return (0);
	}
	if (delta.y && guard_move_axis(game, guard,
			point_new(0, delta.y), step))
		return (1);
	if (delta.x && guard_move_axis(game, guard,
			point_new(delta.x, 0), step))
		return (1);
	return (0);
}

void	move_guard_step(t_game *game, t_entity *guard, t_entity *player)
{
	int	dir;
	int	step;

	if (!guard || !player)
		return ;
	step = (int)guard->speed;
	if (step < 1)
		step = 1;
	if (path_next_dir(game, guard, player->pos, &dir))
	{
		if (guard_move_dir(game, guard, dir, step))
			return ;
	}
	guard_move_direct(game, guard, player->pos, step);
}

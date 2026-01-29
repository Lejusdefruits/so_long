/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_wander.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 02:43:21 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 19:19:39 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const int	g_dx[4] = {1, 0, -1, 0};
static const int	g_dy[4] = {0, -1, 0, 1};

static int	try_move_dir(t_game *game, t_entity *e, int dir, int step)
{
	if (!can_walk(game, e, e->pos.x + g_dx[dir] * step,
			e->pos.y + g_dy[dir] * step))
		return (0);
	e->facing_dir = RUN_RIGHT + dir * 6;
	e->pos.x += g_dx[dir] * step;
	e->pos.y += g_dy[dir] * step;
	if (game && game->map && e->name && is_in(game->map->map_path, "main")
		&& is_in(e->name, "pnj"))
		update_layer_map1(e);
	return (1);
}

static int	move_step(t_game *game, t_entity *e, int dir)
{
	int			i;
	int			step;

	step = (int)(e->speed * 0.4f);
	if (step < 1)
		step = 1;
	else if (step > 8)
		step = 8;
	i = -1;
	while (++i < 4)
		if (try_move_dir(game, e, (dir + i) % 4, step))
			return (1);
	return (0);
}

static void	try_start_move(t_game *game, t_entity *e, int seed, long now)
{
	long	elapsed;
	int		dir;

	dir = seed & 3;
	elapsed = now - e->last_move_time;
	if (elapsed >= 4000 + ((seed >> 5) % 1000) && move_step(game, e, dir))
		e->last_move_time = now;
}

static void	update_running(t_game *game, t_entity *e, long now, int seed)
{
	int		dir;
	long	elapsed;

	dir = (e->facing_dir % 24) / 6;
	elapsed = now - e->last_move_time;
	if (elapsed >= 3000 + ((seed >> 2) % 600))
	{
		e->facing_dir = IDLE_RIGHT + dir * 6;
		e->last_move_time = now;
		return ;
	}
	if (!move_step(game, e, dir) && elapsed >= 1500 + (seed % 300))
	{
		e->facing_dir = IDLE_RIGHT + dir * 6;
		e->last_move_time = now;
	}
}

void	wander_entity(t_game *game, t_entity *e, long now)
{
	int		seed;

	if (!game || !e || !e->name || !e->animated || !e->visible
		|| is_in(e->name, "sec"))
		return ;
	if (dialog_lock_entity(game, e))
		return ;
	seed = (e->last_move_time + (long)e) / 13;
	if (e->facing_dir < RUN_RIGHT || e->facing_dir > RUN_DOWN)
	{
		try_start_move(game, e, seed, now);
		return ;
	}
	update_running(game, e, now, seed);
}

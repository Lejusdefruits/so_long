/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_animation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 05:57:49 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 09:46:31 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	dir_data(int idx, int axis)
{
	if (axis == 0)
	{
		if (idx == 0)
			return (IDLE_RIGHT);
		if (idx == 1)
			return (IDLE_LEFT);
		if (idx == 2)
			return (IDLE_UP);
		return (IDLE_DOWN);
	}
	if (axis == 1)
	{
		if (idx == 0)
			return (1);
		if (idx == 1)
			return (-1);
		return (0);
	}
	if (idx == 2)
		return (-1);
	if (idx == 3)
		return (1);
	return (0);
}

static int	tile_is_wall(t_game *game, int tile_x, int tile_y)
{
	if (!game || !game->map || !game->map->map_grid)
		return (1);
	if (!in_bounds(tile_x, tile_y, game->map->width, game->map->height))
		return (1);
	if (game->map->map_grid[tile_y][tile_x] == '1')
		return (1);
	return (0);
}

static void	turn_entity(t_game *game, t_entity *e)
{
	int	tile_x;
	int	tile_y;
	int	i;
	int	start;
	int	dir;

	if (!e || !e->animated)
		return ;
	start = ((int []){0, 2, 1, 3})[(e->facing_dir % 24) / 6];
	tile_x = (e->pos.x + entity_frame_width(e) / 2) / FRAME_WIDTH;
	tile_y = (e->pos.y + entity_frame_height(e) - 1) / FRAME_WIDTH;
	i = 0;
	while (++i <= 4)
	{
		dir = (start + i) % 4;
		if (!tile_is_wall(game, tile_x + dir_data(dir, 1),
				tile_y + dir_data(dir, 2)))
		{
			e->facing_dir = dir_data(dir, 0);
			return ;
		}
	}
}

static void	update_entity(t_game *game, t_entity *entity, long now)
{
	if (!entity)
		return ;
	if (entity->animated)
	{
		if (entity->last_turn_time == 0)
			entity->last_turn_time = now;
		else if (now - entity->last_turn_time >= 3000)
		{
			turn_entity(game, entity);
			entity->last_turn_time = now;
		}
		wander_entity(game, entity, now);
		entity->frame_counter++;
		if (entity->frame_counter >= 5)
		{
			entity->current_frame = (entity->current_frame + 1) % NB_FRAME;
			entity->frame_counter = 0;
		}
	}
}

void	animate_entities(t_game *game)
{
	int				i;
	long			now;
	struct timeval	tv;

	if (!game || !game->map || !game->map->entity)
		return ;
	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	i = 0;
	while (i < game->map->nb_entity)
	{
		update_entity(game, game->map->entity[i], now);
		i++;
	}
}

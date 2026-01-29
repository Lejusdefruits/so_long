/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_door.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const int	g_dx[4] = {1, 0, -1, 0};
static const int	g_dy[4] = {0, -1, 0, 1};

static t_rect	door_interact_rect(t_entity *player)
{
	int		dir;
	t_point	pos;
	int		w;
	int		h;

	dir = (player->facing_dir % 24) / 6;
	w = FRAME_WIDTH;
	h = FRAME_HEIGHT / 2;
	pos.x = player->pos.x + (FRAME_WIDTH / 2)
		+ g_dx[dir] * (FRAME_WIDTH / 2);
	pos.y = player->pos.y + (FRAME_HEIGHT / 2)
		+ g_dy[dir] * (FRAME_HEIGHT / 3);
	return (rect_new(pos.x - (w / 2), pos.y - (h / 2), w, h));
}

static t_entity	*find_door_in_area(t_game *game, t_rect area, int visible_only)
{
	int			i;
	t_entity	*e;
	t_rect		box;

	if (!game || !game->map || !game->map->entity)
		return (NULL);
	i = 0;
	while (i < game->map->nb_entity)
	{
		e = game->map->entity[i];
		if (e && e->name && is_in(e->name, "door_"))
		{
			if (visible_only && !e->visible)
			{
				i++;
				continue ;
			}
			box = rect_new(e->pos.x, e->pos.y,
					entity_frame_width(e), entity_frame_height(e));
			if (rects_intersect(area, box))
				return (e);
		}
		i++;
	}
	return (NULL);
}

static t_entity	*find_door_pair(t_game *game, t_entity *door)
{
	int			i;
	t_entity	*e;

	if (!game || !game->map || !door)
		return (NULL);
	i = 0;
	while (i < game->map->nb_entity)
	{
		e = game->map->entity[i];
		if (e && e != door && e->name && is_in(e->name, "door_")
			&& e->pos.x == door->pos.x && e->pos.y == door->pos.y)
			return (e);
		i++;
	}
	return (NULL);
}

int	try_swap_door(t_game *game, t_entity *player, long now)
{
	t_entity	*door;
	t_entity	*pair;
	t_rect		area;

	if (!game || !player || !game->badge_collected)
		return (0);
	if (!game->keys[KEY_ENTER_IDX] || game->door_swap_until)
		return (0);
	area = door_interact_rect(player);
	door = find_door_in_area(game, area, 1);
	if (!door)
		return (0);
	pair = find_door_pair(game, door);
	if (!pair)
		return (0);
	door->visible = 0;
	pair->visible = 1;
	game->door_swap_map = game->map;
	game->door_swap_from = door;
	game->door_swap_to = pair;
	game->door_swap_until = now + 2000;
	game->keys[KEY_ENTER_IDX] = 0;
	return (1);
}

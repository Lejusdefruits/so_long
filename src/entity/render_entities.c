/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_entities.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 05:19:38 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/06 16:42:02 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	entity_frame_idx(t_entity *entity)
{
	int	idx;

	idx = 0;
	if (!entity->animated)
		return (idx);
	idx = entity->facing_dir + entity->current_frame;
	if (idx < 0 || idx >= entity->total_frames)
		idx = 0;
	return (idx);
}

static void	draw_entity(t_game *game, t_entity *e, int cam_x, int cam_y)
{
	int	frame_idx;
	int	w;
	int	h;
	int	x;
	int	y;

	frame_idx = entity_frame_idx(e);
	if (!e->frames[frame_idx].img)
		return ;
	w = entity_frame_width(e);
	h = entity_frame_height(e);
	x = e->pos.x + cam_x;
	y = e->pos.y + cam_y;
	if (x + w <= 0 || y + h <= 0 || x >= game->win_width
		|| y >= game->win_height)
		return ;
	put_img_to_img_transparent(&game->canvas, &e->frames[frame_idx],
		point_new(x, y), 0x000000);
}

void	render_entities(t_game *game, int cam_x, int cam_y)
{
	int	j;

	if (!game || !game->map || !game->map->entity)
		return ;
	j = 0;
	while (j < game->map->nb_entity)
	{
		if (game->map->entity[j] && game->map->entity[j]->visible
			&& game->map->entity[j]->frames)
			draw_entity(game, game->map->entity[j], cam_x, cam_y);
		j++;
	}
}

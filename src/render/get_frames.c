/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_frames.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 04:40:16 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 07:16:04 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	build_frames(t_game *game, t_entity *entity, int cols,
		int frame_count)
{
	int		i;
	t_point	start;
	int		frame_w;
	int		frame_h;

	i = 0;
	frame_w = entity_frame_width(entity);
	frame_h = entity_frame_height(entity);
	while (i < frame_count)
	{
		start.x = (i % cols) * frame_w;
		start.y = (i / cols) * frame_h;
		if (!fill_frame(game, entity, &entity->frames[i], start))
		{
			free_frames(game, entity->frames, i);
			entity->frames = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

int	get_frames(t_game *game, t_entity *entity)
{
	int	cols;
	int	rows;
	int	frame_count;

	if (!validate_sprite(entity, &cols, &rows, &frame_count))
		return (0);
	entity->total_frames = frame_count;
	entity->frames = alloc_frames(frame_count);
	if (!entity->frames)
		return (0);
	return (build_frames(game, entity, cols, frame_count));
}

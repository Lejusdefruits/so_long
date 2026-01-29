/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame_dimensions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 13:06:07 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 00:06:13 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	default_or_value(int value, int fallback)
{
	if (value > 0)
		return (value);
	return (fallback);
}

static int	clamp_frame_size(int size, int sheet_size, int fallback)
{
	int	final_size;

	final_size = default_or_value(size, fallback);
	if (final_size <= 0)
		return (fallback);
	if (final_size > sheet_size || sheet_size % final_size != 0)
		return (sheet_size);
	return (final_size);
}

int	entity_frame_width(t_entity *entity)
{
	if (!entity || !entity->spritesheet.img)
		return (FRAME_WIDTH);
	return (clamp_frame_size(entity->width, entity->spritesheet.width,
			FRAME_WIDTH));
}

int	entity_frame_height(t_entity *entity)
{
	if (!entity || !entity->spritesheet.img)
		return (FRAME_HEIGHT);
	return (clamp_frame_size(entity->height, entity->spritesheet.height,
			FRAME_HEIGHT));
}

int	validate_sprite(t_entity *entity, int *cols, int *rows, int *frame_count)
{
	int	frame_w;
	int	frame_h;

	if (!entity || !entity->spritesheet.img)
		return (0);
	frame_w = entity_frame_width(entity);
	frame_h = entity_frame_height(entity);
	if (frame_w <= 0 || frame_h <= 0)
		return (0);
	*cols = entity->spritesheet.width / frame_w;
	*rows = entity->spritesheet.height / frame_h;
	if (*cols <= 0 || *rows <= 0)
		return (0);
	*frame_count = (*cols) * (*rows);
	if (*frame_count <= 0)
		return (0);
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   laser_detection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 23:57:40 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 23:57:40 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static t_rect	player_body_from_feet(t_rect feet)
{
	const int	body_top = feet.y - (FRAME_HEIGHT - feet.height);
	const int	body_left = feet.x - (FRAME_WIDTH - feet.width) / 2;

	return (rect_new(body_left, body_top, FRAME_WIDTH, FRAME_HEIGHT));
}

static t_rect	horizontal_beam(t_entity *laser)
{
	int	h;
	int	thickness;

	h = entity_frame_height(laser);
	thickness = h / 2;
	if (thickness < 6)
		thickness = 6;
	return (rect_new(laser->pos.x - 2,
			laser->pos.y + h / 2 - thickness / 2,
			entity_frame_width(laser) + 4, thickness));
}

int	is_laser(const char *name)
{
	return (name && is_in(name, "lza"));
}

int	is_laser_off(const char *name)
{
	return (name && is_in(name, "lze"));
}

int	laser_detects_player(t_entity *laser, t_rect feet)
{
	t_rect	beam;
	t_rect	target;
	int		extra;
	int		padding;

	if (entity_frame_width(laser) >= entity_frame_height(laser))
	{
		beam = horizontal_beam(laser);
		extra = 2;
		if (feet.y >= beam.y)
			extra = 8;
		target = rect_new(feet.x, feet.y - extra,
				feet.width, feet.height + extra * 2);
	}
	else
	{
		padding = 2;
		beam = rect_new(laser->pos.x - padding, laser->pos.y - padding,
				entity_frame_width(laser) + padding * 2,
				entity_frame_height(laser) + padding * 2);
		target = player_body_from_feet(feet);
	}
	return (rects_intersect(beam, target));
}

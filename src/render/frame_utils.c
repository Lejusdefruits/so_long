/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 18:17:30 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 02:29:30 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	clear_right_border(t_entity *entity, t_img *frame)
{
	int	y;

	if (!entity || !entity->name)
		return ;
	if (ft_strncmp(entity->name, "pnj_", 4) != 0 || frame->width < 1)
		return ;
	y = 0;
	while (y < frame->height)
	{
		put_pixel_to_img(frame, frame->width - 1, y, 0x000000);
		y++;
	}
}

t_img	*alloc_frames(int count)
{
	t_img	*frames;

	frames = malloc(sizeof(t_img) * count);
	if (!frames)
		return (NULL);
	return (frames);
}

void	copy_pixel_data(t_entity *entity, t_img *frame, t_point start)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < frame->height)
	{
		x = 0;
		while (x < frame->width)
		{
			color = get_pixel_color(&entity->spritesheet, start.x + x,
					start.y + y);
			put_pixel_to_img(frame, x, y, color);
			x++;
		}
		y++;
	}
	clear_right_border(entity, frame);
}

int	fill_frame(t_game *game, t_entity *entity, t_img *frame, t_point start)
{
	int	frame_w;
	int	frame_h;

	frame_w = entity_frame_width(entity);
	frame_h = entity_frame_height(entity);
	if (!create_new_img(game, frame_w, frame_h, frame))
		return (0);
	copy_pixel_data(entity, frame, start);
	return (1);
}

void	free_frames(t_game *game, t_img *frames, int frame_count)
{
	int	i;

	if (!frames)
		return ;
	i = 0;
	while (i < frame_count)
	{
		if (frames[i].img)
			mlx_destroy_image(game->mlx, frames[i].img);
		i++;
	}
	free(frames);
}

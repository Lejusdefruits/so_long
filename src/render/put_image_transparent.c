/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_image_transparent.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 18:56:52 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/06 11:55:28 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	init_bounds(t_bounds *b, t_img *dst, t_img *src,
				t_point pos)
{
	b->start_y = 0;
	b->start_x = 0;
	if (pos.y < 0)
		b->start_y = -pos.y;
	if (pos.x < 0)
		b->start_x = -pos.x;
	b->end_y = src->height;
	b->end_x = src->width;
	if (pos.y + src->height > dst->height)
		b->end_y = dst->height - pos.y;
	if (pos.x + src->width > dst->width)
		b->end_x = dst->width - pos.x;
}

static unsigned int	blend_color(unsigned int dst, unsigned int src,
				t_blend *blend)
{
	int	rgb[3];

	rgb[0] = (((dst >> 16) & 0xFF) * blend->inv
			+ ((src >> 16) & 0xFF) * blend->alpha) / 255;
	rgb[1] = (((dst >> 8) & 0xFF) * blend->inv
			+ ((src >> 8) & 0xFF) * blend->alpha) / 255;
	rgb[2] = ((dst & 0xFF) * blend->inv
			+ (src & 0xFF) * blend->alpha) / 255;
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

static void	copy_line(unsigned int *dst_data, unsigned int *src_data,
				t_bounds *b, t_blend *blend)
{
	int				x;
	unsigned int	src;
	unsigned int	dst;

	x = b->start_x;
	while (x < b->end_x)
	{
		src = src_data[x];
		if ((src & 0x00FFFFFF) != (blend->transparent & 0x00FFFFFF))
		{
			if (blend->alpha >= 255)
				dst_data[x] = src;
			else
			{
				dst = dst_data[x];
				dst_data[x] = blend_color(dst, src, blend);
			}
		}
		x++;
	}
}

void	put_img_to_img_transparent(t_img *dst, t_img *src, t_point pos,
			int transparent_color)
{
	t_bounds		b;
	int				stride[2];
	int				y;
	t_blend			blend;
	unsigned int	*src_line;

	if (!dst || !src || !dst->addr || !src->addr
		|| pos.y + src->height < 0 || pos.y >= dst->height
		|| pos.x + src->width < 0 || pos.x >= dst->width)
		return ;
	blend = (t_blend){255, 0, transparent_color};
	init_bounds(&b, dst, src, pos);
	stride[0] = dst->line_length / 4;
	stride[1] = src->line_length / 4;
	y = b.start_y;
	while (y < b.end_y)
	{
		src_line = (unsigned int *)src->addr + (y * stride[1]);
		copy_line((unsigned int *)dst->addr
			+ ((pos.y + y) * stride[0]) + pos.x, src_line, &b, &blend);
		y++;
	}
}

void	put_img_to_img_alpha(t_img *dst, t_img *src, t_point pos, int alpha)
{
	t_bounds		b;
	int				stride[2];
	int				y;
	t_blend			blend;
	unsigned int	*src_line;

	if (!dst || !src || !dst->addr || !src->addr || alpha <= 0
		|| pos.y + src->height < 0 || pos.y >= dst->height
		|| pos.x + src->width < 0 || pos.x >= dst->width)
		return ;
	if (alpha > 255)
		alpha = 255;
	blend = (t_blend){alpha, 255 - alpha, 0x000000};
	init_bounds(&b, dst, src, pos);
	stride[0] = dst->line_length / 4;
	stride[1] = src->line_length / 4;
	y = b.start_y;
	while (y < b.end_y)
	{
		src_line = (unsigned int *)src->addr + (y * stride[1]);
		copy_line((unsigned int *)dst->addr
			+ ((pos.y + y) * stride[0]) + pos.x, src_line, &b, &blend);
		y++;
	}
}

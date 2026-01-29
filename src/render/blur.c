/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 10:12:00 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/10 10:12:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	init_blur_ctx(t_blur_ctx *ctx, t_img *src, t_img *dst, int scale)
{
	if (!ctx || !src || !dst || !src->addr || !dst->addr)
		return (0);
	if (scale < 1)
		return (0);
	if (src->width != dst->width || src->height != dst->height)
		return (0);
	ctx->src = (unsigned int *)src->addr;
	ctx->dst = (unsigned int *)dst->addr;
	ctx->src_stride = src->line_length / 4;
	ctx->dst_stride = dst->line_length / 4;
	ctx->scale = scale;
	ctx->limit.x = src->width;
	ctx->limit.y = src->height;
	return (1);
}

static void	accumulate_block(t_blur_ctx *ctx, int start_x, int start_y,
				t_blur_sum *sum)
{
	int				x;
	int				y;
	unsigned int	color;

	y = start_y;
	while (y < start_y + ctx->scale && y < ctx->limit.y)
	{
		x = start_x;
		while (x < start_x + ctx->scale && x < ctx->limit.x)
		{
			color = ctx->src[(y * ctx->src_stride) + x];
			sum->sum[0] += (color >> 16) & 0xFF;
			sum->sum[1] += (color >> 8) & 0xFF;
			sum->sum[2] += color & 0xFF;
			sum->count++;
			x++;
		}
		y++;
	}
}

static unsigned int	average_block(t_blur_ctx *ctx, int start_x, int start_y)
{
	t_blur_sum	sum;

	sum.sum[0] = 0;
	sum.sum[1] = 0;
	sum.sum[2] = 0;
	sum.count = 0;
	accumulate_block(ctx, start_x, start_y, &sum);
	if (sum.count == 0)
		return (0x000000);
	return (((sum.sum[0] / sum.count) << 16)
		| ((sum.sum[1] / sum.count) << 8)
		| (sum.sum[2] / sum.count));
}

static void	fill_block(t_blur_ctx *ctx, int start_x, int start_y,
				unsigned int color)
{
	int	x;
	int	y;

	y = start_y;
	while (y < start_y + ctx->scale && y < ctx->limit.y)
	{
		x = start_x;
		while (x < start_x + ctx->scale && x < ctx->limit.x)
		{
			ctx->dst[(y * ctx->dst_stride) + x] = color;
			x++;
		}
		y++;
	}
}

int	blur_img_downscale(t_img *src, t_img *dst, int scale)
{
	t_blur_ctx		ctx;
	int				x;
	int				y;
	unsigned int	color;

	if (!init_blur_ctx(&ctx, src, dst, scale))
		return (0);
	y = 0;
	while (y < ctx.limit.y)
	{
		x = 0;
		while (x < ctx.limit.x)
		{
			color = average_block(&ctx, x, y);
			fill_block(&ctx, x, y, color);
			x += ctx.scale;
		}
		y += ctx.scale;
	}
	return (1);
}

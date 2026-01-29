/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_resolve.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

extern t_path_buf	g_path_buf;
extern const int	g_path_dx[4];
extern const int	g_path_dy[4];

static int	reduce_target_idx(t_path_ctx *ctx)
{
	while (g_path_buf.prev[ctx->target_idx] != -1
		&& g_path_buf.prev[ctx->target_idx] != ctx->start_idx)
		ctx->target_idx = g_path_buf.prev[ctx->target_idx];
	if (g_path_buf.prev[ctx->target_idx] == -1)
		return (0);
	return (1);
}

static t_point	step_delta(t_path_ctx *ctx)
{
	t_point	start;
	t_point	target;

	start = point_new(ctx->start_idx % g_path_buf.width,
			ctx->start_idx / g_path_buf.width);
	target = point_new(ctx->target_idx % g_path_buf.width,
			ctx->target_idx / g_path_buf.width);
	return (point_new(target.x - start.x, target.y - start.y));
}

static void	set_out_dir(int *out_dir, int dir)
{
	if (out_dir)
		*out_dir = dir;
}

int	resolve_direction(t_path_ctx *ctx, int *out_dir)
{
	t_point	delta;
	int		i;

	if (ctx->target_idx == ctx->start_idx)
		return (0);
	if (!reduce_target_idx(ctx))
		return (0);
	delta = step_delta(ctx);
	i = 0;
	while (i < 4)
	{
		if (delta.x == g_path_dx[i] && delta.y == g_path_dy[i])
		{
			set_out_dir(out_dir, i);
			return (1);
		}
		i++;
	}
	return (0);
}

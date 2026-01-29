/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_find.c                                    :+:      :+:    :+:   */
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

int		init_path_ctx(t_game *game, t_entity *e,
			t_point goal_px, t_path_ctx *ctx);
void	path_update_best(t_path_ctx *ctx, int idx, t_point pos);
int		entity_can_stand(t_game *game, t_entity *e, int x, int y);
int		resolve_direction(t_path_ctx *ctx, int *out_dir);

static void	bfs_queue_init(t_path_ctx *ctx)
{
	g_path_buf.head = 0;
	g_path_buf.tail = 0;
	g_path_buf.queue[g_path_buf.tail++] = ctx->start_idx;
	g_path_buf.visited[ctx->start_idx] = g_path_buf.stamp;
	g_path_buf.prev[ctx->start_idx] = -1;
}

static void	bfs_try_neighbor(t_path_ctx *ctx, t_point pos, int idx, int i)
{
	t_point	candidate;
	int		tx;
	int		ty;

	tx = pos.x + g_path_dx[i];
	ty = pos.y + g_path_dy[i];
	if (!in_bounds(tx, ty, g_path_buf.width, g_path_buf.height)
		|| g_path_buf.visited[ty * g_path_buf.width + tx] == g_path_buf.stamp)
		return ;
	candidate.x = tx * FRAME_WIDTH + ctx->tile_off.x - ctx->ref_off.x;
	candidate.y = ty * FRAME_WIDTH + ctx->tile_off.y - ctx->ref_off.y;
	if (!entity_can_stand(ctx->game, ctx->entity, candidate.x, candidate.y))
		return ;
	g_path_buf.visited[ty * g_path_buf.width + tx] = g_path_buf.stamp;
	g_path_buf.prev[ty * g_path_buf.width + tx] = idx;
	g_path_buf.queue[g_path_buf.tail++] = ty * g_path_buf.width + tx;
}

static int	bfs_search(t_path_ctx *ctx)
{
	int		idx;
	int		i;
	t_point	pos;

	bfs_queue_init(ctx);
	while (g_path_buf.head < g_path_buf.tail)
	{
		idx = g_path_buf.queue[g_path_buf.head++];
		if (ctx->goal_idx != -1 && idx == ctx->goal_idx)
			return (ctx->target_idx = ctx->goal_idx, 1);
		pos = point_new(idx % g_path_buf.width, idx / g_path_buf.width);
		if (idx != ctx->start_idx)
			path_update_best(ctx, idx, pos);
		i = 0;
		while (i < 4)
			bfs_try_neighbor(ctx, pos, idx, i++);
	}
	if (ctx->best_idx == -1)
		return (0);
	ctx->target_idx = ctx->best_idx;
	return (1);
}

int	path_next_dir(t_game *game, t_entity *entity,
		t_point goal_px, int *out_dir)
{
	t_path_ctx	ctx;

	if (!game || !entity)
		return (0);
	if (!init_path_ctx(game, entity, goal_px, &ctx))
		return (0);
	if (!bfs_search(&ctx))
		return (0);
	return (resolve_direction(&ctx, out_dir));
}

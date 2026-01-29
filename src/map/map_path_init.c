/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_init.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

extern t_path_buf	g_path_buf;

int		ensure_path_buf(t_game *game, t_path_buf *buf);
t_rect	entity_hitbox(t_entity *e, int x, int y);
int		entity_can_stand(t_game *game, t_entity *e, int x, int y);

static int	set_ref_offsets(t_entity *e, t_path_ctx *ctx)
{
	t_rect	hit;
	t_point	ref_pos;
	int		tx;
	int		ty;

	hit = entity_hitbox(e, e->pos.x, e->pos.y);
	ref_pos.x = hit.x + hit.width / 2;
	ref_pos.y = hit.y + hit.height / 2;
	ctx->ref_off.x = ref_pos.x - e->pos.x;
	ctx->ref_off.y = ref_pos.y - e->pos.y;
	ctx->tile_off.x = ref_pos.x % FRAME_WIDTH;
	ctx->tile_off.y = ref_pos.y % FRAME_WIDTH;
	if (ctx->tile_off.x < 0)
		ctx->tile_off.x += FRAME_WIDTH;
	if (ctx->tile_off.y < 0)
		ctx->tile_off.y += FRAME_WIDTH;
	tx = ref_pos.x / FRAME_WIDTH;
	ty = ref_pos.y / FRAME_WIDTH;
	if (!in_bounds(tx, ty, g_path_buf.width, g_path_buf.height))
		return (0);
	ctx->start_idx = ty * g_path_buf.width + tx;
	return (1);
}

static void	set_goal_data(t_game *game, t_entity *e, t_point goal_px,
		t_path_ctx *ctx)
{
	t_point	pos;

	ctx->goal_tile.x = (goal_px.x + ctx->ref_off.x) / FRAME_WIDTH;
	ctx->goal_tile.y = (goal_px.y + ctx->ref_off.y) / FRAME_WIDTH;
	ctx->goal_idx = ctx->goal_tile.y * g_path_buf.width + ctx->goal_tile.x;
	if (!in_bounds(ctx->goal_tile.x, ctx->goal_tile.y,
			g_path_buf.width, g_path_buf.height))
		ctx->goal_idx = -1;
	if (ctx->goal_idx != -1)
	{
		pos.x = ctx->goal_tile.x * FRAME_WIDTH + ctx->tile_off.x
			- ctx->ref_off.x;
		pos.y = ctx->goal_tile.y * FRAME_WIDTH + ctx->tile_off.y
			- ctx->ref_off.y;
		if (!entity_can_stand(game, e, pos.x, pos.y))
			ctx->goal_idx = -1;
	}
	ctx->best_idx = -1;
	ctx->best_dist = INT_MAX;
}

void	path_update_best(t_path_ctx *ctx, int idx, t_point pos)
{
	int	dist;

	dist = abs(pos.x - ctx->goal_tile.x) + abs(pos.y - ctx->goal_tile.y);
	if (dist < ctx->best_dist)
	{
		ctx->best_dist = dist;
		ctx->best_idx = idx;
	}
}

int	init_path_ctx(t_game *game, t_entity *e, t_point goal_px, t_path_ctx *ctx)
{
	if (!game || !e)
		return (0);
	if (!ensure_path_buf(game, &g_path_buf))
		return (0);
	ctx->game = game;
	ctx->entity = e;
	if (!set_ref_offsets(e, ctx))
		return (0);
	set_goal_data(game, e, goal_px, ctx);
	return (1);
}

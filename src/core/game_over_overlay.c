/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_over_overlay.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 10:45:00 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/09 10:45:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	load_game_over_entity(t_game *game)
{
	t_entity	*e;
	char		*name;

	e = ft_calloc(1, sizeof(*e));
	name = ft_strdup("game_over");
	if (!e || !name)
		return (free(e), free(name), 0);
	if (!init_entity_base(game, e, name, point_new(0, 0)))
		return (free(name), free(e), 0);
	e->colls = 0;
	e->visible = 1;
	game->game_over_entity = e;
	return (1);
}

void	show_game_over_overlay(t_game *game)
{
	if (!game)
		return ;
	if (!game->game_over_entity && !load_game_over_entity(game))
		return ;
	game->show_game_over = 1;
	game->blur_ready = 0;
}

void	hide_game_over_overlay(t_game *game)
{
	if (!game)
		return ;
	game->show_game_over = 0;
	game->blur_ready = 0;
}

void	render_game_over_overlay(t_game *game, t_img *dst)
{
	t_entity	*e;
	t_point		pos;

	if (!game || !dst || !game->show_game_over || !game->game_over_entity)
		return ;
	e = game->game_over_entity;
	pos = point_new((game->win_width - entity_frame_width(e)) / 2,
			(game->win_height - entity_frame_height(e)) / 3);
	if (e->frames && e->frames[0].img)
		put_img_to_img_transparent(dst, &e->frames[0], pos, 0x000000);
}

void	destroy_game_over_overlay(t_game *game)
{
	if (!game || !game->game_over_entity)
		return ;
	if (game->game_over_entity->frames)
		free_frames(game, game->game_over_entity->frames,
			game->game_over_entity->total_frames);
	if (game->game_over_entity->spritesheet.img)
		mlx_destroy_image(game->mlx, game->game_over_entity->spritesheet.img);
	if (game->game_over_entity->name)
		free(game->game_over_entity->name);
	free(game->game_over_entity);
	game->game_over_entity = NULL;
	game->show_game_over = 0;
}

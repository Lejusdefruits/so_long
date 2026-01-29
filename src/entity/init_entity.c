/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_entity.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 20:14:25 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/12 14:31:31 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	set_anim_props(t_entity *entity)
{
	if (!entity || !entity->spritesheet.img)
		return ;
	entity->animated = 0;
	if (entity->spritesheet.width == 1152
		&& entity->spritesheet.height == 192)
	{
		entity->width = FRAME_WIDTH;
		entity->height = FRAME_HEIGHT;
		entity->animated = 1;
		return ;
	}
	if (entity->width <= 0)
		entity->width = entity->spritesheet.width;
	if (entity->height <= 0)
		entity->height = entity->spritesheet.height;
}

int	init_entity_base(t_game *game, t_entity *entity, char *name,
			t_point spawn)
{
	char	*sprite_path;

	entity->layer = game->map->nb_layers - 1;
	entity->facing_dir = IDLE_DOWN;
	entity->up_layer = 1;
	entity->speed = 7;
	entity->current_frame = 0;
	entity->frame_counter = 0;
	entity->name = name;
	entity->frames = NULL;
	sprite_path = get_xpm_path(SPRITES_DIR, name);
	if (!sprite_path)
		return (0);
	if (!load_xpm_to_img(game->mlx, sprite_path, &entity->spritesheet))
		return (free(sprite_path), 0);
	free(sprite_path);
	set_anim_props(entity);
	if (!get_frames(game, entity))
		return (0);
	entity->pos = spawn;
	return (1);
}

static int	init_player_entity(t_game *game, t_entity *player, int base_layer)
{
	t_point	spawn;

	ft_bzero(player, sizeof(*player));
	player->visible = 1;
	player->layer = base_layer;
	spawn = point_new(game->map->spawn_point.x * FRAME_WIDTH,
			game->map->spawn_point.y * FRAME_WIDTH
			- (FRAME_HEIGHT - FRAME_WIDTH));
	if (!init_entity_base(game, player, "player", spawn))
		return (0);
	return (1);
}

int	init_all_entity(t_game *game, t_entity *player, int base_layer)
{
	if (!init_player_entity(game, player, base_layer))
		return (0);
	return (load_entities(game));
}

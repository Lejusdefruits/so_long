/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_sprite.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	set_anim_props(t_entity *entity)
{
	if (!entity || !entity->spritesheet.img)
		return ;
	entity->animated = 0;
	if (entity->spritesheet.width == SPRITE_WIDTH
		&& entity->spritesheet.height == SPRITE_HEIGHT)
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

int	set_entity_sprite(t_game *game, t_entity *entity, const char *name)
{
	t_img	new_sheet;
	char	*path;

	if (!game || !entity || !name)
		return (0);
	ft_bzero(&new_sheet, sizeof(new_sheet));
	path = get_xpm_path(SPRITES_DIR, (char *)name);
	if (!path)
		return (0);
	if (!load_xpm_to_img(game->mlx, path, &new_sheet))
		return (free(path), 0);
	free(path);
	if (entity->frames)
		free_frames(game, entity->frames, entity->total_frames);
	entity->frames = NULL;
	if (entity->spritesheet.img)
		mlx_destroy_image(game->mlx, entity->spritesheet.img);
	entity->spritesheet = new_sheet;
	set_anim_props(entity);
	entity->current_frame = 0;
	entity->frame_counter = 0;
	if (!get_frames(game, entity))
		return (0);
	return (1);
}

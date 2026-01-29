/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 11:09:12 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 12:09:48 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_entities(t_game *game, t_map *map)
{
	int			i;
	t_entity	*e;

	if (!map || !map->entity)
		return ;
	i = 0;
	while (i < map->nb_entity)
	{
		e = map->entity[i];
		if (e)
		{
			if (e->frames)
				free_frames(game, e->frames, e->total_frames);
			if (e->spritesheet.img)
				mlx_destroy_image(game->mlx, e->spritesheet.img);
			if (e->name)
				free(e->name);
			free(e);
		}
		i++;
	}
	free(map->entity);
	map->entity = NULL;
	map->nb_entity = 0;
}

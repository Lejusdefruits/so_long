/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_loader.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 16:20:35 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 14:33:05 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	set_entity_flags(t_entity *entity, char **tmp)
{
	entity->colls = 0;
	entity->visible = 1;
	if (tmp[3])
		entity->colls = atoi(tmp[3]) != 0;
	if (tmp[4])
		entity->visible = atoi(tmp[4]) != 0;
}

static int	init_entity_from_tokens(t_game *game, char **tmp, t_entity **out)
{
	t_entity	*entity;
	char		*name;

	if (!tmp[0] || !tmp[1] || !tmp[2])
		return (0);
	entity = ft_calloc(1, sizeof(*entity));
	name = ft_strdup(tmp[2]);
	if (!entity || !name)
		return (free(entity), free(name), 0);
	if (!init_entity_base(game, entity, name,
			point_new(atoi(tmp[0]), atoi(tmp[1]))))
		return (free(name), free(entity), 0);
	set_entity_flags(entity, tmp);
	if (game && is_in(name, "jokond"))
		entity->visible = !game->jokond_hidden;
	if (game && is_in(name, "badge") && game->badge_collected)
		entity->visible = 0;
	*out = entity;
	return (1);
}

static int	add_entity_from_line(t_game *game, char *line, int idx)
{
	char		**tmp;
	t_entity	*entity;

	tmp = ft_split(line, ' ');
	if (!tmp)
		return (0);
	if (!init_entity_from_tokens(game, tmp, &entity))
		return (free_split_array(tmp), 0);
	game->map->entity[idx] = entity;
	free_split_array(tmp);
	return (1);
}

static int	load_entities_from_lines(t_game *game, char **tmp)
{
	int	i;
	int	idx;

	game->map->entity = ft_calloc(game->map->nb_entity + 1,
			sizeof(*game->map->entity));
	if (!game->map->entity)
		return (free_split_array(tmp), 0);
	i = 0;
	idx = 0;
	while (tmp[i])
	{
		if (add_entity_from_line(game, tmp[i], idx))
			idx++;
		i++;
	}
	game->map->nb_entity = idx;
	free_split_array(tmp);
	return (1);
}

int	load_entities(t_game *game)
{
	char	**tmp;
	char	*path;
	int		status;

	path = ft_strjoin(game->map->map_path, "/ber/entity.txt");
	if (!path)
		return (0);
	status = read_file(path, &tmp, &game->map->nb_entity, NULL);
	free(path);
	if (!status)
	{
		game->map->nb_entity = 0;
		game->map->entity = NULL;
		return (1);
	}
	return (load_entities_from_lines(game, tmp));
}

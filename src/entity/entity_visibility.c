/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_visibility.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 21:31:58 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 16:56:22 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	write_entity_line(int fd, t_entity *e)
{
	char	*name;
	char	buf[256];
	int		len;

	name = "";
	if (e->name)
		name = e->name;
	len = snprintf(buf, sizeof(buf), "%d %d %s %d %d\n",
			e->pos.x, e->pos.y, name, e->colls, e->visible);
	if (len < 0 || len >= (int) sizeof(buf))
		return (0);
	return (write(fd, buf, len) == len);
}

int	save_entities(t_game *game)
{
	int		fd;
	char	*path;
	int		i;
	int		ok;

	if (!game || !game->map)
		return (0);
	path = ft_strjoin(game->map->map_path, "/ber/entity.txt");
	if (!path)
		return (0);
	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	free(path);
	if (fd < 0)
		return (0);
	i = 0;
	ok = 1;
	while (ok && i < game->map->nb_entity)
	{
		if (game->map->entity[i]
			&& !write_entity_line(fd, game->map->entity[i]))
			ok = 0;
		i++;
	}
	close(fd);
	return (ok);
}

int	set_entity_visibility(t_game *game, const char *name, int visible)
{
	int	i;
	int	found;

	if (!game || !game->map || !game->map->entity || !name)
		return (0);
	visible = (visible != 0);
	found = 0;
	i = 0;
	while (i < game->map->nb_entity)
	{
		if (game->map->entity[i] && game->map->entity[i]->name
			&& ft_strncmp(game->map->entity[i]->name, name,
				ft_strlen(name) + 1) == 0)
		{
			game->map->entity[i]->visible = visible;
			found = 1;
		}
		i++;
	}
	if (!found)
		return (0);
	if (is_in(name, "jokond"))
		return (1);
	return (save_entities(game));
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_action.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 10:10:00 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/14 10:10:00 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	handle_dressing_action(t_game *game, t_entity *player);

static char	*check_action_zone(char **actions, int i, t_point player_pos)
{
	char	**tmp;
	t_rect	zone;
	char	*result;

	tmp = ft_split(actions[i], ' ');
	if (!tmp || !tmp[0] || !tmp[1] || !tmp[2] || !tmp[3] || !tmp[4])
		return (free_split_array(tmp), NULL);
	zone = rect_new(ft_atoi(tmp[0]), ft_atoi(tmp[1]),
			ft_atoi(tmp[2]), ft_atoi(tmp[3]));
	result = NULL;
	if (point_in_rect(player_pos, zone))
		result = ft_strdup(tmp[4]);
	free_split_array(tmp);
	return (result);
}

static int	is_map_action(const char *action)
{
	char	*map_dir;
	int		exists;

	if (!action)
		return (0);
	map_dir = build_map_path(action);
	if (!map_dir)
		return (0);
	exists = access(map_dir, F_OK) == 0;
	free(map_dir);
	return (exists);
}

static int	handle_custom_action(t_game *game, t_entity *player,
		const char *action)
{
	if (!action)
		return (0);
	if (is_in(action, "jokond"))
	{
		set_entity_visibility(game, "jokond", 0);
		game->jokond_hidden = 1;
		return (1);
	}
	if (is_in(action, "dressing"))
		return (handle_dressing_action(game, player));
	return (0);
}

static int	block_action(t_game *game, t_entity *player, char *result,
		char *map_path)
{
	int	enter;

	enter = game->keys[KEY_ENTER_IDX];
	if (is_in(result, "exit") && !game->jokond_hidden)
	{
		update_ber(game, player, map_path);
		free(result);
		return (1);
	}
	if (!enter && !is_map_action(result) && !is_in(result, "exit"))
	{
		update_ber(game, player, map_path);
		free(result);
		return (1);
	}
	if (handle_custom_action(game, player, result))
	{
		free(result);
		return (1);
	}
	return (0);
}

char	*scan_actions(t_game *game, t_entity *player,
		t_point player_pos, char *map_path)
{
	int		i;
	char	*result;

	i = 0;
	while (game->map->actions[i])
	{
		result = check_action_zone(game->map->actions, i, player_pos);
		if (result && block_action(game, player, result, map_path))
			result = NULL;
		if (result)
			return (result);
		i++;
	}
	return (NULL);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 11:48:34 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 21:35:46 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	validate_input_map(char *map_name)
{
	t_game	tmp_game;
	t_map	*tmp_map;

	if (!map_name)
		return (0);
	ft_bzero(&tmp_game, sizeof(t_game));
	tmp_map = malloc(sizeof(t_map));
	if (!tmp_map)
		return (0);
	ft_bzero(tmp_map, sizeof(t_map));
	tmp_map->map_path = build_map_path(map_name);
	if (!tmp_map->map_path)
		return (free(tmp_map), 0);
	tmp_game.map = tmp_map;
	if (!init_map(&tmp_game) || !get_map_data(&tmp_game)
		|| !parse_map(&tmp_game))
		return (free_map(&tmp_game, tmp_map), 0);
	free_map(&tmp_game, tmp_map);
	return (1);
}

static int	setup_hooks(t_game *game, t_game_data *data)
{
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 3, 1L << 1, key_release, game);
	mlx_hook(game->win, 17, 0, close_window, game);
	mlx_loop_hook(game->mlx, game_loop, data);
	return (1);
}

static int	start_game(t_game *game, t_entity *player, t_game_data *data,
			char *input_map)
{
	if (!validate_input_map(input_map))
		return (printf("err map invalide: %s\n", input_map), 0);
	printf("validation ok pour la map: '%s'\n", input_map);
	printf("map de départ: 'main'\n\n");
	if (!__init__(game, player, "main", 0))
		return (printf("\nerr init\n"), 0);
	game->player = player;
	printf("chargement des layers\n");
	if (!load_layers(game))
		return (printf("\nerr chargement layers\n"), 0);
	data->game = game;
	data->player = player;
	printf("layers chargés\n\n");
	printf("lancement de la game loop\n");
	printf("appuyez sur ESC pour quitter\n\n");
	return (1);
}

int	main(int argc, char *argv[])
{
	t_game		game;
	t_entity	player;
	t_game_data	data;

	if (argc != 2)
		return (printf("err usage: %s <map_name>\n", argv[0]), 1);
	if (!start_game(&game, &player, &data, argv[1]))
		return (1);
	setup_hooks(&game, &data);
	mlx_loop(game.mlx);
	cleanup_game(&game, &player);
	printf("\nprogramme terminé\n");
	return (0);
}

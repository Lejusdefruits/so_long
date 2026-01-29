/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_layers.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 06:37:11 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/05 19:12:29 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <dirent.h>

static int	has_xpm_extension(const char *name)
{
	size_t	len;

	if (!name)
		return (0);
	len = ft_strlen(name);
	return (len > 4 && ft_strncmp(name + len - 4, ".xpm", 4) == 0);
}

static void	free_file_list(char **files, int count)
{
	int	i;

	if (!files)
		return ;
	i = 0;
	while (i < count)
	{
		free(files[i]);
		i++;
	}
	free(files);
}

static void	sort_strings(char **arr, int count)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < count - 1)
	{
		j = i + 1;
		while (j < count)
		{
			if (ft_strncmp(arr[i], arr[j],
					ft_strlen(arr[i]) + ft_strlen(arr[j])) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static char	**gather_layer_files(const char *dir_path, int *count)
{
	DIR				*dir;
	struct dirent	*entry;
	char			**files;
	int				i;

	*count = count_xpm_files(dir_path);
	if (*count <= 0)
		return (NULL);
	files = ft_calloc(*count + 1, sizeof(char *));
	if (!files)
		return (NULL);
	dir = opendir(dir_path);
	i = 0;
	while (1)
	{
		entry = readdir(dir);
		if (!entry || i >= *count)
			break ;
		if (entry->d_name[0] != '.' && has_xpm_extension(entry->d_name))
			files[i++] = ft_strjoin(dir_path, entry->d_name);
	}
	closedir(dir);
	sort_strings(files, *count);
	return (files);
}

int	load_layers(t_game *game)
{
	int		i;
	char	**files;
	int		file_count;

	if (!game->map)
		return (0);
	files = gather_layer_files(game->map->map_path, &file_count);
	if (!files || file_count <= 0)
		return (free_file_list(files, file_count), 0);
	if (file_count > 6)
		file_count = 6;
	ft_bzero(game->layers, sizeof(game->layers));
	i = 0;
	while (i < file_count)
	{
		if (!load_xpm_to_img(game->mlx, files[i], &game->layers[i]))
			return (free_file_list(files, file_count), 0);
		i++;
	}
	game->map->nb_layers = file_count;
	game->layers_loaded = 1;
	free_file_list(files, file_count);
	return (1);
}

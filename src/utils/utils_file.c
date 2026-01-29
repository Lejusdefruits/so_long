/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:42:24 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/06 21:28:36 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <dirent.h>

char	*get_xpm_path(const char *dir, char *name)
{
	char	*result;
	char	*temp;

	temp = ft_strjoin(name, ".xpm");
	if (!temp)
		return (NULL);
	result = ft_strjoin(dir, temp);
	free(temp);
	return (result);
}

char	*build_map_path(const char *map_name)
{
	char	*temp;
	char	*result;

	if (!map_name)
		return (NULL);
	temp = ft_strjoin(MAPS_DIR, map_name);
	if (!temp)
		return (NULL);
	result = ft_strjoin(temp, "/");
	free(temp);
	return (result);
}

static int	has_xpm_extension(const char *name)
{
	size_t	len;

	if (!name)
		return (0);
	len = ft_strlen(name);
	return (len > 4 && ft_strncmp(name + len - 4, ".xpm", 4) == 0);
}

int	count_xpm_files(const char *dir_path)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	if (!dir_path)
		return (0);
	dir = opendir(dir_path);
	if (!dir)
		return (0);
	count = 0;
	while (1)
	{
		entry = readdir(dir);
		if (!entry)
			break ;
		if (entry->d_name[0] == '.')
			continue ;
		if (has_xpm_extension(entry->d_name))
			count++;
	}
	closedir(dir);
	return (count);
}

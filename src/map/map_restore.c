/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_restore.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 12:15:51 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/08 12:15:51 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

static char	*backup_path(const char *map)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(MAP_BACKUP_DIR, map);
	if (!tmp)
		return (NULL);
	res = ft_strjoin(tmp, ".ber");
	free(tmp);
	return (res);
}

static char	*map_path(const char *map)
{
	char	*dir;
	char	*res;

	dir = build_map_path(map);
	if (!dir)
		return (NULL);
	res = ft_strjoin(dir, "ber/map.ber");
	free(dir);
	return (res);
}

static int	copy_file(const char *src, const char *dst)
{
	char	buf[4096];
	int		s;
	int		d;
	ssize_t	n;

	s = open(src, O_RDONLY);
	if (s < 0)
		return (0);
	d = open(dst, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (d < 0)
		return (close(s), 0);
	n = read(s, buf, sizeof(buf));
	while (n > 0)
	{
		if (write(d, buf, n) != n)
			return (close(s), close(d), 0);
		n = read(s, buf, sizeof(buf));
	}
	close(s);
	close(d);
	return (n == 0);
}

static int	copy_all_maps(int from_backup)
{
	static const char	*maps[] = {"main", "home", "entrance", "corridor",
		"dino", "maha", "final_room", "shop", "souvenirs", NULL};
	int					i;
	char				*src;
	char				*dst;

	i = 0;
	while (maps[i])
	{
		if (from_backup)
			src = backup_path(maps[i]);
		else
			src = map_path(maps[i]);
		if (from_backup)
			dst = map_path(maps[i]);
		else
			dst = backup_path(maps[i]);
		if (!src || !dst || !copy_file(src, dst))
			return (free(src), free(dst), 0);
		free(src);
		free(dst);
		i++;
	}
	return (1);
}

int	restore_maps_from_backup(void)
{
	struct stat	st;

	if (stat(MAP_BACKUP_DIR, &st) != 0 || !S_ISDIR(st.st_mode))
		return (0);
	return (copy_all_maps(1));
}

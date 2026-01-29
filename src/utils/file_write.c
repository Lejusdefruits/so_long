/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_write.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 07:54:44 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/04 21:42:56 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	write_file(char *path, char *txt)
{
	int	fd;
	int	result;

	fd = open(path, O_WRONLY | O_TRUNC);
	if (fd == -1)
		return (0);
	result = write(fd, txt, ft_strlen(txt));
	close(fd);
	return (result);
}

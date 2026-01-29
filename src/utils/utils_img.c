/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_img.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 02:05:10 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 02:15:10 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	put_pixel_to_img(t_img *img, int x, int y, int color)
{
	char	*pixel;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return ;
	pixel = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)pixel = color;
}

int	get_pixel_color(t_img *img, int x, int y)
{
	char	*pixel;
	int		color;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return (0x00000000);
	pixel = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	color = *(unsigned int *)pixel;
	return (color);
}

int	create_new_img(t_game *game, int width, int height, t_img *img)
{
	img->width = width;
	img->height = height;
	img->img = mlx_new_image(game->mlx, width, height);
	if (!img->img)
		return (0);
	img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel,
			&img->line_length, &img->endian);
	return (1);
}

int	load_xpm_to_img(void *mlx, char *filename, t_img *img)
{
	img->img = mlx_xpm_file_to_image(mlx, filename, &img->width, &img->height);
	if (!img->img)
		return (0);
	img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel,
			&img->line_length, &img->endian);
	return (1);
}

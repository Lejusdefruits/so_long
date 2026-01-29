/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_img_color.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 14:25:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/13 14:25:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	fill_img_color(t_img *img, int color)
{
	unsigned int	*data;
	int				total_pixels;
	int				i;

	data = (unsigned int *)img->addr;
	total_pixels = img->width * img->height;
	i = 0;
	while (i < total_pixels)
	{
		data[i] = color;
		i++;
	}
}

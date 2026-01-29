/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_geom.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 20:53:47 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/17 01:03:07 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_point	point_new(int x, int y)
{
	t_point	p;

	p.x = x;
	p.y = y;
	return (p);
}

t_rect	rect_new(int x, int y, int w, int h)
{
	t_rect	r;

	r.x = x;
	r.y = y;
	r.width = w;
	r.height = h;
	return (r);
}

int	in_bounds(int x, int y, int width, int height)
{
	if (x < 0 || y < 0)
		return (0);
	if (x >= width || y >= height)
		return (0);
	return (1);
}

int	point_in_rect(t_point p, t_rect r)
{
	if (p.x < r.x || p.y < r.y)
		return (0);
	if (p.x >= r.x + r.width || p.y >= r.y + r.height)
		return (0);
	return (1);
}

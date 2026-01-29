/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   day_night_filter.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:10:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/13 13:10:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

static int	clamp_hold(void)
{
	int	hold;

	hold = DAY_NIGHT_HOLD_MS;
	if (hold * 2 > DAY_NIGHT_CYCLE_MS)
		hold = DAY_NIGHT_CYCLE_MS / 4;
	return (hold);
}

static int	day_night_factor(long now)
{
	int	hold;
	int	transition;
	int	phase;
	int	delta;

	hold = clamp_hold();
	transition = (DAY_NIGHT_CYCLE_MS - (hold * 2)) / 2;
	if (transition <= 0)
		return (DAY_BRIGHTNESS);
	phase = now % DAY_NIGHT_CYCLE_MS;
	delta = DAY_BRIGHTNESS - NIGHT_BRIGHTNESS;
	if (phase < hold)
		return (NIGHT_BRIGHTNESS);
	phase -= hold;
	if (phase < transition)
		return (NIGHT_BRIGHTNESS + (phase * delta) / transition);
	phase -= transition;
	if (phase < hold)
		return (DAY_BRIGHTNESS);
	phase -= hold;
	return (DAY_BRIGHTNESS - (phase * delta) / transition);
}

static unsigned int	darken_color(unsigned int color, int factor)
{
	int	r;
	int	g;
	int	b;

	r = ((color >> 16) & 0xFF) * factor / 255;
	g = ((color >> 8) & 0xFF) * factor / 255;
	b = (color & 0xFF) * factor / 255;
	return ((r << 16) | (g << 8) | b);
}

void	apply_day_night_filter(t_game *game, t_img *img)
{
	unsigned int	*data;
	int				total;
	int				i;
	int				factor;

	if (!game)
		return ;
	if (!img || !img->addr || !game->map || !game->map->map_path
		|| !is_in(game->map->map_path, "main"))
	{
		game->day_night_factor = DAY_BRIGHTNESS;
		return ;
	}
	factor = day_night_factor(now_ms());
	game->day_night_factor = factor;
	data = (unsigned int *)img->addr;
	total = img->width * img->height;
	i = 0;
	while (i < total)
	{
		data[i] = darken_color(data[i], factor);
		i++;
	}
}

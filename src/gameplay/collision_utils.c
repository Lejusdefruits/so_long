/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jubrouss <jubrouss@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 23:55:21 by jubrouss          #+#    #+#             */
/*   Updated: 2025/12/07 23:55:21 by jubrouss         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	rects_intersect(t_rect a, t_rect b)
{
	return (!(a.x >= b.x + b.width || a.x + a.width <= b.x
			|| a.y >= b.y + b.height || a.y + a.height <= b.y));
}

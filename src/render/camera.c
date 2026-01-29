/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:40:00 by juu               #+#    #+#             */
/*   Updated: 2026/01/12 16:40:00 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	update_camera(t_game *game, t_entity *player)
{
	if (!game || !player)
		return ;
	game->screen_x = (game->win_width / 2)
		- (player->pos.x + (FRAME_WIDTH / 2));
	game->screen_y = (game->win_height / 2)
		- (player->pos.y + (FRAME_HEIGHT / 2));
}

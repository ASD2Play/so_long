/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fireball_update.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:11:19 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:26:57 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fireball movement and animation controller.
 * Manages the continuous movement and visual updates of fireball hazards.
 * Implements horizontal movement with boundary checking and position reset,
 * handles animation frame cycling for fluid visual representation,
 * updates all fireball instances simultaneously for consistent game state,
 * and includes safety checks to prevent updates during game state transitions.
 */

void	update_single_fireball(t_game *game, int index)
{
	int	current_x;
	int	next_x;
	int	f;

	if (!game->fireball.images[0])
		return ;
	current_x = game->fireball.positions_x[index];
	next_x = current_x + FIREBALL_SPEED;
	if (next_x >= game->fireball.end_x[index])
	{
		reset_fireball_position(game, index);
		return ;
	}
	game->fireball.positions_x[index] = next_x;
	f = -1;
	while (++f < 9)
	{
		if (game->fireball.images[f] && game->fireball.images[f]->instances)
			game->fireball.images[f]->instances[index].x = next_x;
	}
	update_fireball_frame(game, index);
}

void	update_fireball_positions(t_game *game)
{
	int	i;

	i = -1;
	while (++i < game->fireball.fireball_count)
		update_single_fireball(game, i);
}

void	update_fireball_animation(void *param)
{
	t_game	*game;
	double	current_time;

	game = (t_game *)param;
	if (!game || game->game_over || game->changing_level || !game->game_started)
		return ;
	current_time = mlx_get_time();
	if (current_time - game->fireball.last_update < FIREBALL_ANIM_SPEED)
		return ;
	game->fireball.frame_current = (game->fireball.frame_current + 1) % 9;
	game->fireball.last_update = current_time;
	game->fireball.is_active = true;
	update_fireball_positions(game);
}

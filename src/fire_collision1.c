/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_collision1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:09:25 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:20:41 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire collision handler.
 * Manages player death sequence when colliding with fire hazards.
 * Implements state transition to death state, decrements player lives,
 * updates the HUD to reflect life loss, sets death animation timer,
 * and systematically disables all normal player animation sprites
 * (idle and run) to prepare for death animation sequence.
 */

static void	disable_player_idle(t_game *game)
{
	int	j;

	j = 0;
	while (j < IDLE_FRAMES)
	{
		if (game->player.idle[j])
			game->player.idle[j]->instances[0].enabled = 0;
		j++;
	}
}

static void	disable_player_run(t_game *game)
{
	int	j;

	j = 0;
	while (j < RUN_FRAMES)
	{
		if (game->player.run_right[j])
			game->player.run_right[j]->instances[0].enabled = 0;
		if (game->player.run_left[j])
			game->player.run_left[j]->instances[0].enabled = 0;
		j++;
	}
}

void	handle_fire_collision(t_game *game)
{
	game->player.state = STATE_DIE;
	game->lives--;
	update_hud(game);
	game->player.death_timer = mlx_get_time();
	disable_player_idle(game);
	disable_player_run(game);
}

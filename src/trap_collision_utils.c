/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trap_collision_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:25:37 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:57:59 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player state management for hazard interactions.
 * Handles player response to dangerous game elements.
 * Implements:
 * - Trap collision detection and appropriate player state transition
 * - Life counter decrement with HUD update
 * - Death state timing initialization for respawn sequence
 * - Comprehensive player animation frame disabling
 * - Separate handlers for different animation categories
 * 
 * Provides the critical functionality for managing player death events
 * triggered by environmental hazards. The system ensures proper visual
 * feedback by disabling all player animation frames and setting the
 * appropriate death state, while also updating game statistics and
 * preparing for the respawn sequence with proper timing initialization.
 */

static void	disable_player_idle_frames(t_game *game)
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

static void	disable_player_run_frames(t_game *game)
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

void	disable_player_frames(t_game *game)
{
	disable_player_idle_frames(game);
	disable_player_run_frames(game);
}

void	handle_trap_collision(t_game *game)
{
	game->player.state = STATE_DIE;
	game->lives--;
	update_hud(game);
	game->player.death_timer = mlx_get_time();
	disable_player_frames(game);
}

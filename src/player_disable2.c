/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_disable2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:49:13 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:48:15 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player animation visibility control system.
 * Manages the display state of player animation sequences.
 * Implements:
 * - Selective disabling of specific animation categories (idle, run, die)
 * - Instance-level visibility toggling for animation frames
 * - Comprehensive animation state management across all player states
 * - Null-safe operations to prevent runtime errors
 * 
 * Provides a modular approach to animation visibility control,
 * allowing specific animation sets to be disabled independently
 * or all animations to be disabled at once. This system supports
 * state transitions, screen changes, and temporary visibility
 * adjustments without resource deallocation.
 */

void	disable_player_animations_idle(t_game *game)
{
	int	i;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
		{
			game->player.idle[i]->enabled = false;
			if (game->player.idle[i]->instances)
				game->player.idle[i]->instances[0].enabled = false;
		}
		i++;
	}
}

void	disable_player_animations_run(t_game *game)
{
	int	i;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
		{
			game->player.run_right[i]->enabled = false;
			if (game->player.run_right[i]->instances)
				game->player.run_right[i]->instances[0].enabled = false;
		}
		if (game->player.run_left[i])
		{
			game->player.run_left[i]->enabled = false;
			if (game->player.run_left[i]->instances)
				game->player.run_left[i]->instances[0].enabled = false;
		}
		i++;
	}
}

void	disable_player_animations_die(t_game *game)
{
	int	i;

	i = 0;
	while (i < DIE_FRAMES)
	{
		if (game->player.die[i])
		{
			game->player.die[i]->enabled = false;
			if (game->player.die[i]->instances)
				game->player.die[i]->instances[0].enabled = false;
		}
		i++;
	}
}

void	disable_player_animations(t_game *game)
{
	disable_player_animations_idle(game);
	disable_player_animations_run(game);
	disable_player_animations_die(game);
}

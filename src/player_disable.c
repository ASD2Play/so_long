/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_disable.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:16:12 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:47:37 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player sprite visibility control system.
 * Manages the visual state of player animation sprites.
 * Implements:
 * - Comprehensive disabling of all player animation frames
 * - Separate handlers for each animation state (idle, run left, run right)
 * - Instance-level visibility control for all sprite instances
 * - Offscreen positioning (-1000,-1000) to ensure sprites are not visible
 * - Thorough null-checking to prevent access violations
 * 
 * Provides a robust mechanism for temporarily hiding player sprites
 * without deallocating resources, useful during state transitions,
 * game pauses, or when the player should not be visible.
 * Ensures complete visual cleanup by handling both sprite and
 * instance-level visibility properties.
 */

static void	disable_idle_frames(t_game *game)
{
	int			i;
	uint32_t	j;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
		{
			game->player.idle[i]->enabled = false;
			if (game->player.idle[i]->instances)
			{
				j = 0;
				while (j < game->player.idle[i]->count)
				{
					game->player.idle[i]->instances[j].enabled = false;
					game->player.idle[i]->instances[j].x = -1000;
					game->player.idle[i]->instances[j].y = -1000;
					j++;
				}
			}
		}
		i++;
	}
}

static void	disable_run_right_frames(t_game *game)
{
	int			i;
	uint32_t	j;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
		{
			game->player.run_right[i]->enabled = false;
			if (game->player.run_right[i]->instances)
			{
				j = 0;
				while (j < game->player.run_right[i]->count)
				{
					game->player.run_right[i]->instances[j].enabled = false;
					game->player.run_right[i]->instances[j].x = -1000;
					game->player.run_right[i]->instances[j].y = -1000;
					j++;
				}
			}
		}
		i++;
	}
}

static void	disable_run_left_frames(t_game *game)
{
	int			i;
	uint32_t	j;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_left[i])
		{
			game->player.run_left[i]->enabled = false;
			if (game->player.run_left[i]->instances)
			{
				j = 0;
				while (j < game->player.run_left[i]->count)
				{
					game->player.run_left[i]->instances[j].enabled = false;
					game->player.run_left[i]->instances[j].x = -1000;
					game->player.run_left[i]->instances[j].y = -1000;
					j++;
				}
			}
		}
		i++;
	}
}

void	disable_player_sprites_simple(t_game *game)
{
	if (!game)
		return ;
	disable_idle_frames(game);
	disable_run_right_frames(game);
	disable_run_left_frames(game);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_frames.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:44:51 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:49:51 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player animation frame activation and state management system.
 * Controls the visual representation of player movement and direction.
 * Implements:
 * - Selective enabling of specific animation frames based on player state
 * - Directional animation selection (left/right) based on movement input
 * - Position synchronization between player coordinates and sprite instances
 * - Movement state detection and appropriate animation state transitions
 * 
 * Provides a comprehensive system for translating player movement input
 * into appropriate visual feedback, ensuring the correct animation frame
 * is displayed at the player's current position with proper directional
 * orientation. Maintains clean state transitions between idle and running
 * animations based on player movement status.
 */

void	enable_idle_frame(t_game *game, int frame)
{
	mlx_image_t	*img;

	if (frame < IDLE_FRAMES && game->player.idle[frame])
	{
		img = game->player.idle[frame];
		img->enabled = true;
		img->instances[0].enabled = true;
		img->instances[0].x = game->player.x;
		img->instances[0].y = game->player.y;
	}
}

void	enable_run_frame(t_game *game, int frame)
{
	mlx_image_t	*img;

	if (game->player.direction == RIGHT
		&& frame < RUN_FRAMES && game->player.run_right[frame])
	{
		img = game->player.run_right[frame];
		img->enabled = true;
		img->instances[0].enabled = true;
		img->instances[0].x = game->player.x;
		img->instances[0].y = game->player.y;
	}
	else if (game->player.direction == LEFT
		&& frame < RUN_FRAMES && game->player.run_left[frame])
	{
		img = game->player.run_left[frame];
		img->enabled = true;
		img->instances[0].enabled = true;
		img->instances[0].x = game->player.x;
		img->instances[0].y = game->player.y;
	}
}

void	update_player_direction(t_game *game, int dx)
{
	if (dx > 0)
		game->player.direction = RIGHT;
	else if (dx < 0)
		game->player.direction = LEFT;
}

void	update_player_animation_state(t_game *game, int dx, int dy)
{
	if (dx || dy)
	{
		game->player.state = STATE_RUNNING;
		game->player.is_moving = true;
	}
	else
	{
		game->player.state = STATE_IDLE;
		game->player.is_moving = false;
	}
}

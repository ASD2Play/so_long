/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:47:22 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:53:01 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player animation frame display management system.
 * Controls the visibility and positioning of active animation frames.
 * Implements:
 * - State-specific frame display logic (running vs. idle animations)
 * - Direction-aware sprite selection for running animations
 * - Current frame calculation with proper modulo wrapping
 * - Precise positioning of visible frames at player coordinates
 * - Comprehensive sprite disabling functionality for clean state transitions
 * 
 * Provides a robust system for ensuring only the correct animation frame
 * is visible at any given time, with proper positioning based on the
 * player's current location and movement direction. Includes utilities
 * for completely hiding sprites when needed, moving them far off-screen
 * to ensure they don't interfere with gameplay visuals.
 */

void	show_current_frame_running(t_game *game, int current_frame)
{
	mlx_image_t	*img;

	if (game->player.direction == RIGHT
		&& game->player.run_right[current_frame])
	{
		img = game->player.run_right[current_frame];
		img->enabled = true;
		img->instances[0].enabled = true;
		img->instances[0].x = game->player.x;
		img->instances[0].y = game->player.y;
	}
	else if (game->player.direction == LEFT
		&& game->player.run_left[current_frame])
	{
		img = game->player.run_left[current_frame];
		img->enabled = true;
		img->instances[0].enabled = true;
		img->instances[0].x = game->player.x;
		img->instances[0].y = game->player.y;
	}
}

void	show_current_frame_idle(t_game *game, int current_frame)
{
	mlx_image_t	*img;

	if (game->player.idle[current_frame])
	{
		img = game->player.idle[current_frame];
		img->enabled = true;
		img->instances[0].enabled = true;
		img->instances[0].x = game->player.x;
		img->instances[0].y = game->player.y;
	}
}

void	show_current_frame(t_game *game)
{
	int	current_frame;
	int	max_frames;

	if (game->player.state == STATE_RUNNING)
		max_frames = RUN_FRAMES;
	else
		max_frames = IDLE_FRAMES;
	current_frame = game->player.frame % max_frames;
	if (game->player.state == STATE_RUNNING)
		show_current_frame_running(game, current_frame);
	else
		show_current_frame_idle(game, current_frame);
}

void	disable_player_sprites_part1(t_game *game)
{
	int			i;
	uint32_t	j;
	mlx_image_t	*img;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
		{
			img = game->player.idle[i];
			j = 0;
			while (j < img->count)
			{
				img->instances[j].enabled = false;
				img->instances[j].x = -9999;
				img->instances[j].y = -9999;
				j++;
			}
		}
		i++;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:19:46 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:59:28 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Trap animation and visibility cycle system.
 * Manages the visual state and timing of hazard elements.
 * Implements:
 * - Timed visibility cycling (2-second intervals)
 * - Frame-by-frame animation for active trap elements
 * - Comprehensive frame disabling for invisible state
 * - Instance-specific visibility control for multiple traps
 * - Time-based animation progression with configurable speed
 * 
 * Provides a dynamic hazard system with alternating visibility
 * that creates gameplay challenge through timing-based obstacles.
 * The system manages both the visibility cycle (traps appearing and
 * disappearing) and the animation of visible traps, ensuring all
 * trap instances are synchronized in their animation state while
 * maintaining proper frame timing and visual consistency.
 */

void	disable_trap_frames(t_game *game)
{
	int	i;
	int	f;

	i = 0;
	while (i < game->trap.trap_count)
	{
		f = 0;
		while (f < TRAP_FRAMES)
		{
			game->trap.frames[f]->instances[i].enabled = 0;
			f++;
		}
		i++;
	}
}

void	update_trap_frames(t_game *game)
{
	int	i;
	int	f;

	i = 0;
	while (i < game->trap.trap_count)
	{
		f = 0;
		while (f < TRAP_FRAMES)
		{
			game->trap.frames[f]->instances[i].enabled = 0;
			f++;
		}
		game->trap.frames[game->trap.frame_current]->instances[i].enabled = 1;
		i++;
	}
}

void	update_trap_animation(void *param)
{
	t_game	*game;
	double	current_time;

	game = (t_game *)param;
	current_time = mlx_get_time();
	if (current_time - game->trap.cycle_timer > 2.0)
	{
		game->trap.is_visible = !game->trap.is_visible;
		game->trap.cycle_timer = current_time;
	}
	if (!game->trap.is_visible)
	{
		disable_trap_frames(game);
		return ;
	}
	if (current_time - game->trap.last_update >= TRAP_ANIM_SPEED)
	{
		game->trap.frame_current = (game->trap.frame_current + 1) % TRAP_FRAMES;
		game->trap.last_update = current_time;
		update_trap_frames(game);
	}
}

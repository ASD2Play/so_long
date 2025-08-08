/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_animation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:43:46 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:46:18 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player animation state management system.
 * Controls the visual representation of player character states.
 * Implements:
 * - Time-based animation frame advancement with state-specific timing
 * - State-dependent frame selection (idle, running, death)
 * - Frame visibility management with proper sprite enabling/disabling
 * - Animation cycle handling with appropriate frame limits
 * - Death state detection and transition to respawn sequence
 * 
 * Provides a comprehensive animation system that responds to
 * player state changes with appropriate visual feedback,
 * maintains consistent animation timing, and ensures smooth
 * transitions between different animation sequences.
 */

void	check_animation_update_condition(t_game *game, double current_time,
			bool *should_update)
{
	*should_update = false;
	if (game->player.state == STATE_RUNNING
		&& (current_time - game->player.last_update >= RUN_ANIM_SPEED))
		*should_update = true;
	else if (game->player.state == STATE_IDLE
		&& (current_time - game->player.last_update >= IDLE_ANIM_SPEED))
		*should_update = true;
}

void	handle_animation_update(t_game *game, double current_time)
{
	int		next_frame;
	bool	should_update;

	check_animation_update_condition(game, current_time, &should_update);
	if (!should_update)
		return ;
	next_frame = get_next_frame(game);
	disable_all_player_frames(game);
	update_frame_visibility(game, next_frame);
	game->player.frame = next_frame;
	game->player.last_update = current_time;
}

void	update_player_animation(void *param)
{
	t_game	*game;
	double	current_time;

	game = param;
	if (!game || !game->game_started)
		return ;
	current_time = mlx_get_time();
	if (game->player.state == STATE_DIE)
	{
		check_player_death_state(game);
		return ;
	}
	handle_animation_update(game, current_time);
}

int	get_next_frame(t_game *game)
{
	int	next_frame;
	int	max_frames;

	if (game->player.state == STATE_RUNNING)
		max_frames = RUN_FRAMES;
	else
		max_frames = IDLE_FRAMES;
	next_frame = (game->player.frame + 1) % max_frames;
	return (next_frame);
}

void	update_frame_visibility(t_game *game, int next_frame)
{
	if (game->player.state == STATE_IDLE)
		enable_idle_frame(game, next_frame);
	else if (game->player.state == STATE_RUNNING)
		enable_run_frame(game, next_frame);
}

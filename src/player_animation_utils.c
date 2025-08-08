/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_animation_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:44:20 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:45:30 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player death and respawn management system.
 * Handles the complete lifecycle of player death events.
 * Implements:
 * - Death state detection and appropriate response selection
 * - Timed respawn mechanism with position reset to starting coordinates
 * - Lives counter management for determining game continuation
 * - Game over sequence triggering when lives are depleted
 * - Visual state restoration for player sprites after respawn
 * 
 * Provides a structured approach to player death handling,
 * ensuring proper visual feedback, appropriate timing for respawn,
 * and seamless transition to game over state when necessary.
 */
void	check_player_death_state(t_game *game)
{
	double	current_time;

	current_time = mlx_get_time();
	if (game->lives > 0)
		handle_player_respawn(game, current_time);
	else
		handle_game_over(game);
}

void	handle_player_respawn(t_game *game, double current_time)
{
	if (current_time - game->player.death_timer >= RESPAWN_TIME)
	{
		game->player.state = STATE_IDLE;
		game->player.frame = 0;
		game->player.last_update = current_time;
		game->player.x = game->map.player_start_x * TILE_SIZE;
		game->player.y = game->map.player_start_y * TILE_SIZE;
		if (game->player.idle[0])
		{
			game->player.idle[0]->instances[0].enabled = true;
			game->player.idle[0]->instances[0].x = game->player.x;
			game->player.idle[0]->instances[0].y = game->player.y;
		}
	}
}

void	handle_game_over(t_game *game)
{
	static bool	game_over_shown;

	game_over_shown = false;
	if (!game_over_shown)
	{
		game_over_shown = true;
		load_game_over_screen(game);
		game->game_over = true;
	}
}
